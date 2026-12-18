#!/usr/bin/env python3
"""產生給玩家看的天朝圖鑑：web/codex.html（規劃見 docs/PLAYER_CODEX_PLAN.md）。

和巫師版圖鑑（tools/build_codex.py）共用同一套 mudlib 分析，差別在：
- 只收從出生點（雪亭鎮客棧大堂）沿出口走得到的房間，以及這些房間裡的 NPC、
  NPC 身上與商店裡的東西、這些 NPC 傳授的技能。
- 不寫公式、檔案路徑與英文代碼；NPC 不顯示等級與戰力；技能只寫會增長哪些屬性。
- 要特殊動作才進得去的房間照常顯示，但不說明怎麼進去。
- 解謎才學得到的武功（docs/martial_arts/門派武功對照表.md 學習條件為「解謎」）不列。
- 門派文字讀 docs/catalog/玩家圖鑑_門派.md；故事分頁（神話、編年史）讀 docs/catalog/玩家圖鑑_故事.md。

用法：
    python3 tools/build_player_codex.py                 # 輸出 web/codex.html
    python3 tools/build_player_codex.py 其他輸出路徑.html
"""
import json
import re
import sys
from collections import deque
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_codex as bc  # noqa: E402

ROOT = bc.ROOT
MUD = bc.MUD
TEMPLATE = ROOT / 'tools' / 'codex_player_template.html'
OUT = ROOT / 'web' / 'codex.html'
FACTION_DOC = ROOT / 'docs' / 'catalog' / '玩家圖鑑_門派.md'
SKILL_DOC = ROOT / 'docs' / 'catalog' / '玩家圖鑑_技能.md'
SPELL_DOC = ROOT / 'docs' / 'catalog' / '玩家圖鑑_法術.md'
STORY_DOC = ROOT / 'docs' / 'catalog' / '玩家圖鑑_故事.md'
HELP_DIR = MUD / 'docs' / 'help'
SKILL_TABLE = ROOT / 'docs' / 'martial_arts' / '門派武功對照表.md'
START = '/d/snow/inn_hall'

DIR_ZH = {'north': '北', 'south': '南', 'east': '東', 'west': '西', 'northeast': '東北', 'northwest': '西北',
          'southeast': '東南', 'southwest': '西南', 'up': '上', 'down': '下', 'enter': '進入', 'out': '出去',
          'northup': '北上', 'southup': '南上', 'eastup': '東上', 'westup': '西上',
          'northdown': '北下', 'southdown': '南下', 'eastdown': '東下', 'westdown': '西下'}
ATTR_ZH = {'str': '膂力', 'cor': '膽識', 'cps': '定力', 'int': '悟性', 'wis': '慧根', 'spi': '靈性',
           'con': '根骨', 'dex': '機敏', 'kar': '福緣'}
POOL_ZH = {'gin': '精', 'kee': '氣', 'sen': '神'}
# 基本技能（使用者指示，2026-10-24：左手、雙手兵刃與讀書識字、經脈穴道之學、偷襲暗算技倆、
# 古文造詣、五行陰陽之學也算基本技能）
BASIC_SKILLS = {'force', 'dodge', 'parry', 'unarmed', 'sword', 'blade', 'staff', 'axe', 'dagger', 'pike', 'whip',
                'blunt', 'needle', 'throwing', 'spells', 'magic', 'literate', 'kee anatomy', 'backstab',
                'archaic attainment', 'mysticism'}
USAGE_ZH = {'force': '內功', 'dodge': '閃躲', 'parry': '招架', 'unarmed': '徒手', 'sword': '劍術', 'blade': '刀法',
            'staff': '杖法', 'axe': '斧術', 'dagger': '錐法', 'pike': '槍法', 'whip': '鞭法', 'blunt': '鎚法',
            'needle': '針術', 'spells': '咒術', 'magic': '法術'}
TYPE_ZH = {'martial': '武學', 'magic': '法術', 'spell': '咒術', 'knowledge': '知識', 'skill': '技藝'}


# 不是出口、也不是特殊指令，而是靠 NPC 才過得去的路線（例如付錢給船夫搭渡船）。兩邊互通。
NPC_LINKS = [
    ('/d/wutang/riverside', '/d/ziyan/ferry'),   # 羿水擺渡：五堂鎮河邊 ⇄ 紫煙鎮渡口（d/wutang/npc/ferryman.c 的 BANKS）
]


def reachable(rooms):
    links = {}
    for a, b in NPC_LINKS:
        links.setdefault(a, []).append(b)
        links.setdefault(b, []).append(a)
    seen, q = {START}, deque([START])
    while q:
        r = q.popleft()
        targets = list(rooms[r]['exits'].values()) + [m['to'] for m in rooms[r]['special']] + links.get(r, [])
        for t in targets:
            if t in rooms and t not in seen:
                seen.add(t)
                q.append(t)
    return seen


def faction_of(code):
    m = re.search(r'#define\s+FACTION\s+"([^"]+)"', code)
    define = m.group(1) if m else None
    m = re.search(r'set\(\s*"custom_faction"\s*,\s*(?:"([^"]+)"|FACTION)', code)
    return (m.group(1) or define) if m else None


def taught_skills(code):
    """NPC 的 acquire_skill() 裡肯傳授的技能代碼。"""
    body = bc.func_body(code, 'acquire_skill')
    if not body:
        return []
    out = re.findall(r'case\s+"([^"]+)"', body)
    out += re.findall(r'\bskill\s*==\s*"([^"]+)"', body)
    for lst in re.findall(r'member_array\(\s*skill\s*,\s*\(\{(.*?)\}\)', body, re.S):
        out += re.findall(r'"([^"]+)"', lst)
    for var in re.findall(r'member_array\(\s*skill\s*,\s*(\w+)', body):
        m = re.search(r'\b%s\s*=\s*\(\{(.*?)\}\)' % re.escape(var), code, re.S)
        if m:
            out += re.findall(r'"([^"]+)"', m.group(1))
    return list(dict.fromkeys(out))


def prize_list(code, items_by_id):
    """NPC 的兌換獎品清單（例如珍寶商人收河魚腹珠抽獎的 PRIZES）：[(物品路徑, 數量)]，不取機率。"""
    m = re.search(r'\bPRIZES\s*=\s*\(\{(.*?)\n\}\);', code, re.S)
    if not m:
        return []
    out = []
    for path, amount in re.findall(r'\(\{\s*"([^"]+)"\s*,\s*(\d+)\s*,\s*\d+\s*,\s*\w+\s*\}\)', m.group(1)):
        if path in items_by_id:
            out.append((path, int(amount)))
    return out


def puzzle_skills():
    """門派武功對照表裡學習條件為「解謎」的武功，不公開。"""
    if not SKILL_TABLE.exists():
        return set()
    out = set()
    for line in bc.read(SKILL_TABLE).splitlines():
        cols = [c.strip() for c in line.strip().strip('|').split('|')]
        if len(cols) >= 5:
            code = re.search(r'`([^`]+)`', cols[2])
            if code and '解謎' in cols[4]:
                out.add(code.group(1))
    return out


def skill_lineage():
    """門派武功對照表：技能代碼 -> (師承, 類型)。"""
    out = {}
    if not SKILL_TABLE.exists():
        return out
    for line in bc.read(SKILL_TABLE).splitlines():
        cols = [c.strip() for c in line.strip().strip('|').split('|')]
        if len(cols) >= 4:
            code = re.search(r'`([^`]+)`', cols[2])
            if code:
                out.setdefault(code.group(1), (cols[0], cols[3]))
    return out


def load_factions():
    rows = []
    if not FACTION_DOC.exists():
        return rows
    for line in bc.read(FACTION_DOC).splitlines():
        cols = [c.strip() for c in line.strip().strip('|').split('|')]
        if len(cols) == 5 and cols[2].startswith('/'):
            rows.append({'name': cols[0], 'cls': cols[1], 'master': cols[2], 'entry': cols[3], 'intro': cols[4]})
    return rows


def load_skill_growth():
    """玩家圖鑑_技能.md：技能代碼 -> {entry, pools, attrs}（成長文字，不含經驗值公式）。"""
    out = {}
    if not SKILL_DOC.exists():
        return out
    for line in bc.read(SKILL_DOC).splitlines():
        cols = [c.strip() for c in line.strip().strip('|').split('|')]
        if len(cols) in (4, 5) and cols[0] and not cols[0].startswith(('技能代碼', '---')):
            out[cols[0]] = {'entry': cols[1], 'pools': cols[2], 'attrs': cols[3],
                            'owner': cols[4] if len(cols) == 5 else ''}
    return out


def load_spells():
    """玩家圖鑑_法術.md：技能代碼 -> {'note': 共通特性, 'list': [{name, lv, cost, eff, dmg}]}。"""
    out = {}
    if not SPELL_DOC.exists():
        return out
    for line in bc.read(SPELL_DOC).splitlines():
        cols = [c.strip() for c in line.strip().strip('|').split('|')]
        if len(cols) != 7 or not cols[0] or cols[0].startswith(('技能代碼', '---')):
            continue
        sk = out.setdefault(cols[0], {'note': '', 'list': []})
        if cols[1] == '（共通）':
            sk['note'] = cols[5]
        else:
            sk['list'].append({'name': cols[1], 'cmd': cols[2], 'lv': cols[3], 'cost': cols[4], 'eff': cols[5],
                               'dmg': cols[6]})
    return out


def load_help():
    """遊戲說明檔（mudlib/docs/help/*.txt）裡的技能段落：技能代碼 -> {kind, cond, start, abilities, gain}。

    格式見 CLAUDE.md「說明檔格式」：每項技能一段「◎ 名稱（id）」，依序寫技能種類、學習條件、
    任務起始、特殊能力（每項「●」開頭）、能力提昇。技能自己的說明檔（help <技能>）是詳細版，
    優先採用；門派說明檔（職業.門派.txt）只列技能名稱與指令（2026-12-16 起），沒有詳細版時才用它。圖鑑照說明檔的寫法，不另外寫公式。"""
    out = {}
    if not HELP_DIR.exists():
        return out
    files = sorted(HELP_DIR.glob('*.txt'), key=lambda p: '.' in p.stem)  # 技能自己的說明檔（詳細版）排前面
    for f in files:
        cur = None
        last = None
        for line in re.sub(r'\x1b\[[0-9;]*m', '', bc.read(f)).splitlines():  # 標題列的 HIY 色碼不算內容
            m = re.match(r'^◎\s*(.+?)（([^）]+)）\s*$', line)
            if m:
                code = m.group(2).strip()
                cur = None if code in out else {'kind': '', 'cond': '', 'start': '', 'abilities': [], 'level': '', 'gain': '', 'score': ''}
                if cur is not None:
                    out[code] = cur
                last = None
                continue
            if cur is None:
                continue
            if not line.strip() or line.startswith(('○', '◎')):
                if not line.strip():
                    continue
                cur = None
                continue
            body = line.lstrip('　 ')
            fm = re.match(r'^(技能種類|學習條件|任務起始|特殊能力|練成等級|能力提升|能力提昇|歷練提昇)：(.*)$', body)
            if fm and line.startswith('　') and not line.startswith('　　'):
                key = {'技能種類': 'kind', '學習條件': 'cond', '任務起始': 'start', '特殊能力': None, '練成等級': 'level', '能力提升': 'gain', '能力提昇': 'gain', '歷練提昇': 'score'}[fm.group(1)]
                if key:
                    cur[key] = fm.group(2).strip()
                last = key
            elif line.startswith('　') and not line.startswith('　　') and re.match(r'^(安裝|修練|相關參考|招式)：', body):
                last = None
            elif body.startswith(('●', '‧')):
                item = body[1:].strip()
                if item != '無':
                    cur['abilities'].append(item)
                last = 'abilities'
            elif last == 'abilities' and cur['abilities']:
                cur['abilities'][-1] += body.strip()
            elif last in ('kind', 'cond', 'start', 'level', 'gain', 'score'):
                cur[last] += body.strip()
    return out


def art_info(path):
    """新版武功：招式（名稱、幾級起可用）與給玩家看的簡介 art_desc。"""
    if not path:
        return [], ''
    code = bc.strip_comments(bc.read(ROOT / path))
    moves = []
    m = re.search(r'\bmoves\s*=\s*\(\{(.*?)\}\)\s*;', code, re.S)
    if m:
        for blk in re.findall(r'\(\[(.*?)\]\)', m.group(1), re.S):
            name = re.search(r'"name"\s*:\s*"([^"]+)"', blk)
            lvl = re.search(r'"lvl"\s*:\s*(\d+)', blk)
            if name:
                moves.append([name.group(1), int(lvl.group(1)) if lvl else 0])
    d = re.search(r'\bart_desc\s*=\s*((?:"(?:[^"\\]|\\.)*"\s*\+?\s*)+);', code)
    desc = ''.join(re.findall(r'"((?:[^"\\]|\\.)*)"', d.group(1))) if d else ''
    return moves, desc


def entry_level(path):
    """技能檔指定的學成等級；沒有指定的是 1。"""
    if not path:
        return 1
    code = bc.strip_comments(bc.read(ROOT / path))
    m = re.search(r'query_entry_level\(\)\s*\{\s*return\s*(\w+)', code) or re.search(r'\bart_entry\s*=\s*(\w+)', code)
    if m:
        v = m.group(1)
        if not v.isdigit():  # #define ENTRY_LEVEL 70
            d = re.search(r'#define\s+%s\s+(\d+)' % re.escape(v), code)
            v = d.group(1) if d else '1'
        return max(1, int(v))
    # 只是載入入口的技能檔（inherit 本體）：讀本體
    inh = re.search(r'inherit\s+"(/[^"]+)"', code)
    if inh:
        body = MUD / (inh.group(1).lstrip('/') + ('' if inh.group(1).endswith('.c') else '.c'))
        if body.exists():
            return entry_level(str(body.relative_to(ROOT)))
    return 1


def skill_usage(path):
    """技能檔 valid_enable() 允許的第一個基本技能；載入入口檔讀它繼承的本體。"""
    if not path:
        return None
    code = bc.strip_comments(bc.read(ROOT / path))
    m = re.search(r'usage\s*==\s*"([^"]+)"', bc.func_body(code, 'valid_enable'))
    if m:
        return m.group(1)
    inh = re.search(r'inherit\s+"(/[^"]+)"', code)
    if inh:
        body = MUD / (inh.group(1).lstrip('/') + '.c')
        if body.exists():
            return skill_usage(str(body.relative_to(ROOT)))
    return None


def attr_growth_table():
    src = bc.read(MUD / 'feature' / 'char' / 'skill.c')
    m = re.search(r'ATTR_GROWTH\s*=\s*\(\[(.*?)\]\)', src, re.S)
    return dict(re.findall(r'"([^"]+)"\s*:\s*"(\w+)"', m.group(1))) if m else {}


def attr_calc_data(skill_by_code):
    """屬性成長計算機用的規則：全部從 feature/char/skill.c 讀出，遊戲規則改了重新產生圖鑑就會跟著更新。"""
    src = bc.read(MUD / 'feature' / 'char' / 'skill.c')
    table = attr_growth_table()
    m = re.search(r'int attr_growth_base\(int value\)\s*\{(.*?)\n\}', src, re.S)
    base = [[int(a), int(b)] for a, b in re.findall(r'value\s*<=\s*(\d+)\s*\)\s*return\s*(\d+)', m.group(1))] if m else []
    tail = re.findall(r'return\s*(\d+);', m.group(1)) if m else []
    mm = re.search(r'chance\s*=\s*attr_growth_base\(value\)\s*\*\s*\(100\s*\+\s*lv\)\s*\*\s*(\d+)\s*/\s*(\d+)', src)
    ms = re.search(r'step\s*=\s*\(\((.*?)\)\s*&&\s*this_object\(\)->query_class\(\)\s*!=\s*"thief"\)\s*\?\s*(\d+)\s*:\s*(\d+)', src)
    if not (base and tail and mm and ms):
        raise SystemExit('屬性成長計算機：skill.c 的成長規則格式變了，請更新 attr_calc_data()')
    slow = re.findall(r'skill\s*==\s*"([^"]+)"', ms.group(1))
    fixed = {k: int(v) for k, v in re.findall(r'skill\s*==\s*"([^"]+)"\s*&&\s*lv\s*==\s*(\d+)\s*\)\s*continue', src)}
    # 個別技能的擲骰間隔（例如捕魚技巧 step = 10，不分職業）與起擲等級（lv < N 不擲）。
    own_step = {k: int(v) for k, v in re.findall(r'if\(\s*skill\s*==\s*"([^"]+)"\s*\)\s*step\s*=\s*(\d+)\s*;', src)}
    min_lv = {k: int(v) for k, v in re.findall(r'skill\s*==\s*"([^"]+)"\s*&&\s*lv\s*<\s*(\d+)\s*\)\s*continue', src)}
    skills = []
    for code, attr in table.items():
        s = skill_by_code.get(code) or skill_by_code.get(code.replace(' ', '_')) or {}
        skills.append({'code': code, 'name': s.get('name') or bc.zh(code), 'attr': ATTR_ZH.get(attr, attr),
                       'step': own_step.get(code, int(ms.group(3))),
                       'slowStep': 0 if code in own_step else (int(ms.group(2)) if code in slow else 0),
                       'minLv': min_lv.get(code, 0),
                       'fixed': fixed.get(code, 0)})
    return {'skills': skills, 'base': base, 'baseMax': int(tail[-1]), 'mulNum': int(mm.group(1)), 'mulDen': int(mm.group(2))}


def level_calc_data():
    """升級經驗計算機用的規則：從 daemon/class/*.c 的 set_next_target()、種族檔的基數與等級上限、
    data/chinese.o 的項目名稱讀出；遊戲規則改了重新產生圖鑑就會跟著更新，讀不出來直接報錯。"""
    cdir = MUD / 'daemon' / 'class'
    zh_dict = dict(re.findall(r'"score of ([^"]+)":"([^"]*)"', bc.read(MUD / 'data' / 'chinese.o')))
    safe = re.compile(r'^[\d\s+\-*/()?:<>=]*$')
    classes = []
    for f in sorted(cdir.glob('*.c')):
        src = bc.read(f)
        # 職業的基本稱號：有 rank 稱號系統的職業寫成 refresh_rank(ob, "武者")（docs/RANK_TITLES.md）
        name_m = (re.search(r'refresh_rank\(\s*\w+\s*,\s*"([^"]+)"', src)
                  or re.search(r'query_rank.*?return\s*"([^"]+)"', src, re.S))
        body_m = re.search(r'void\s+set_next_target\s*\([^)]*\)\s*\{(.*?)\n\}', src, re.S)
        if not (name_m and body_m):
            raise SystemExit(f'升級經驗計算機：{f.name} 的格式變了，請更新 level_calc_data()')
        items = []
        # 先去掉註解：註解掉的門檻（例如盜賊暫不列入的偷窺能力）不算升級需求
        body = bc.strip_comments(body_m.group(1))
        for course, expr in re.findall(r'set_target_score\(\s*"([^"]+)"\s*,(.*?)\);', body, re.S):
            e = re.sub(r'\s+', ' ', expr).strip()
            e = e.replace('cur_lv + 1', 'lv').replace('race_coef(ob)', 'coef')
            e = re.sub(r'sq_from\(\s*lv\s*,\s*(\d+)\s*\)', r'sq(\1)', e)
            e = re.sub(r'lin_from\(\s*lv\s*,\s*(\d+)\s*\)', r'lin(\1)', e)
            e = re.sub(r'sq\((\d+)\)', r'(lv>\1?(lv-\1)*(lv-\1):0)', e)
            e = re.sub(r'lin\((\d+)\)', r'(lv>\1?lv-\1:0)', e)
            e = e.replace('coef', 'C').replace('lv', 'L').replace('n', 'N')
            if not safe.match(re.sub(r'[LCN]', '1', e)):
                raise SystemExit(f'升級經驗計算機：{f.name} 的公式讀不懂：{expr.strip()}')
            if course not in zh_dict:
                raise SystemExit(f'升級經驗計算機：data/chinese.o 沒有項目「{course}」的中文名稱')
            items.append({'name': zh_dict[course], 'expr': e})
        classes.append({'id': f.stem, 'name': name_m.group(1), 'items': items})
    cm = re.search(r'#define\s+COMMONER_LEVEL_CAP\s+(\d+)', bc.read(MUD / 'feature' / 'char' / 'score.c'))
    commoner_cap = int(cm.group(1)) if cm else 50
    races = []
    for f in sorted((MUD / 'daemon' / 'race').glob('*.c')):
        src = bc.read(f)
        bm = re.search(r'"commoner_score_base"\s*,\s*(\d+)', src)
        cm2 = re.search(r'"class_level_cap"\s*,\s*\(\[(.*?)\]\)', src, re.S)
        zn = re.search(r'"%s":"([^"]+)"' % f.stem, bc.read(MUD / 'data' / 'chinese.o'))
        if not (bm and cm2 and zn):
            continue   # beast 等不是玩家種族
        caps = {k: int(v) for k, v in re.findall(r'"(\w+)"\s*:\s*(-?\d+)', cm2.group(1))}
        caps['commoner'] = commoner_cap
        races.append({'id': f.stem, 'name': zn.group(1), 'base': int(bm.group(1)), 'caps': caps})
    if not classes or not races:
        raise SystemExit('升級經驗計算機：讀不到職業或種族資料')
    order = ['fighter', 'taoist', 'alchemist', 'soldier', 'scholar', 'monk', 'thief', 'commoner']
    classes.sort(key=lambda c: order.index(c['id']) if c['id'] in order else 99)
    races.sort(key=lambda r: {'human': 0, 'avatar': 1}.get(r['id'], 2))
    return {'classes': classes, 'races': races}


def skill_effects(path):
    """技能檔：練成或升級時增長的屬性、精氣神上限（只取名稱，不取數字）。"""
    if not path:
        return [], []
    code = bc.strip_comments(bc.read(ROOT / path))
    attrs = re.findall(r'set_attr\(\s*"(\w+)"\s*,\s*\w+->query_attr\(\s*"\1"\s*,\s*1\s*\)\s*\+', code)
    pools = re.findall(r'advance_stat\(\s*"(\w+)"', code)
    return attrs, pools


def clean_desc(desc, name):
    """技能檔開頭的說明是寫給開發者看的；去掉括號註記、英文與程式用語，只留中文敘述。"""
    s = re.sub(r'[（(][^）)]*[）)]', '', desc or '')
    out = []
    for sent in re.split(r'[。；]', s):
        sent = sent.strip()
        if not sent or sent == name:
            continue
        parts = [p for p in re.split(r'[，、]', sent) if p.strip() and not re.search(r'[A-Za-z_/]', p)
                 and not re.search(r'設計見|公式|程式|載入|定義|取自|特技|訊息|機率', p)]
        if parts:
            out.append('，'.join(p.strip() for p in parts))
    return ('。'.join(out) + '。') if out else ''


ENHANCE_D = MUD / 'adm' / 'daemons' / 'enhanced.c'
# 詞綴效果的名稱（同 docs/WEAPON_AFFIX.md）
AFFIX_ZH = {**ATTR_ZH, 'attack': '攻擊能力', 'defense': '防禦能力', 'damage': '傷害力', 'armor': '防禦力',
            'spells': '咒術', 'magic': '法術', 'force': '內功', 'parry': '拆招', 'dodge': '縱躍',
            'intimidate': '攻勢等級', 'wittiness': '守勢等級', 'awarness': '警覺性'}
# 遊戲的顏色巨集 -> 圖鑑的 ANSI 色碼（高亮的多一個 1）
ANSI_MACRO = {'BLK': '30', 'RED': '31', 'GRN': '32', 'YEL': '33', 'BLU': '34', 'MAG': '35', 'CYN': '36', 'WHT': '37',
              'HIK': '1;30', 'HIR': '1;31', 'HIG': '1;32', 'HIY': '1;33', 'HIB': '1;34', 'HIM': '1;35', 'HIC': '1;36',
              'HIW': '1;37'}


# ---------------------------------------------------------------- 故事分頁
# 三朝年號（舊官網年表：一百二十四年前武貞、四十八年前智賢、三十年前祐聖登基）。
# 各年只寫年號，不另算距今年數：舊資料的「幾年前」有算頭不算頭的差異，換算會差一年。
ERAS = [('武貞', '於蘭鼎元', '一百二十四年前登基，在位七十六年'),
        ('智賢', '於蘭煜晨', '四十八年前登基，在位十八年'),
        ('祐聖', '於蘭韜', '三十年前登基，當今在位')]


def load_story():
    """讀 docs/catalog/玩家圖鑑_故事.md：## 神話（段落）、## 編年史（- 年份｜月份｜天朝或江湖｜敘述）。
    編年史依時代分組（上古、武貞、智賢、祐聖），同一年的事件放在同一格。"""
    sections = dict(bc.load_md_sections(STORY_DOC))
    myth = [p.strip() for p in sections.get('神話', '').split('\n\n') if p.strip()]
    eras, cur = [], None
    for line in sections.get('編年史', '').splitlines():
        if not line.startswith('- '):
            continue
        year, month, side, text = [x.strip() for x in line[2:].split('｜', 3)]
        era = next((e for e in ERAS if year.startswith(e[0])), None)
        name, ruler, note = era if era else ('上古', '', '')
        if not cur or cur['name'] != name:
            cur = {'name': name, 'ruler': ruler, 'note': note, 'years': []}
            eras.append(cur)
        if not cur['years'] or cur['years'][-1]['label'] != year:
            cur['years'].append({'label': year, 'events': []})
        cur['years'][-1]['events'].append({'month': month, 'side': side, 'text': text})
    return {'myth': myth, 'eras': eras}


def load_affixes():
    """武器詞綴（adm/daemons/enhanced.c 的 AFFIX_PREFIX／AFFIX_SUFFIX／AFFIX_COLOR_CODE 與 roll_affix 的機率）。"""
    if not ENHANCE_D.exists():
        return None
    code = bc.strip_comments(bc.read(ENHANCE_D))
    def block(name):
        m = re.search(r'\b%s\s*=\s*\(\[(.*?)\]\);' % name, code, re.S)
        return m.group(1) if m else ''
    def table(name):
        out = []
        for key, body in re.findall(r'"([^"]+)"\s*:\s*\(\[(.*?)\]\)', block(name), re.S):
            out.append({'name': key, 'fx': [[AFFIX_ZH.get(k, k), v] for k, v in bc.mapping_pairs(body)]})
        return out
    colors = dict(re.findall(r'"([^"]+)"\s*:\s*([A-Z]{3})\b', block('AFFIX_COLOR_CODE')))
    pre, suf = table('AFFIX_PREFIX'), table('AFFIX_SUFFIX')
    for a in pre + suf:
        a['color'] = ANSI_MACRO.get(colors.get(a['name']), '')
    body = bc.func_body(code, 'roll_affix') or ''
    p1 = re.search(r'r\s*>=\s*(\d+)\s*\)\s*affix\s*\[\s*"prefix"', body)
    p2 = re.search(r'r\s*>=\s*(\d+)\s*\)\s*affix\s*\[\s*"suffix"', body)
    a, b = (int(p1.group(1)) if p1 else 80), (int(p2.group(1)) if p2 else 95)
    return {'prefix': pre, 'suffix': suf, 'chance': {'plain': a, 'prefix': b - a, 'both': 100 - b}}


STATIC_MAP = ROOT / 'web' / 'world_static_map.json'
# 網頁版地圖的分層：地面為 0，往下的層為負、往上的層為正（圖鑑由上往下排）。
LOWER_LAYERS = ('地下', '暗道', '密室', '洞穴', '井底')   # 越後面越深
STEP = {'north': (0, -1), 'south': (0, 1), 'east': (1, 0), 'west': (-1, 0), 'northeast': (1, -1),
        'northwest': (-1, -1), 'southeast': (1, 1), 'southwest': (-1, 1)}


def apply_static_map(areas, rooms, ids):
    """地圖座標比照網頁版（使用者指示，2026-12-14）：讀 web/world_static_map.json 的格位與分層。

    網頁版沒收錄的房間，接在有收錄的鄰房旁邊；一個區域有一半以上房間沒收錄，就沿用圖鑑自己的排法。
    同一格疊了好幾間（例如迷宮），網頁版只看得到一格，圖鑑也只畫第一間。"""
    if not STATIC_MAP.exists():
        return
    nodes = {n['id']: n for n in json.loads(STATIC_MAP.read_text(encoding='utf-8'))['nodes']}
    for a in areas:
        rids = a['rids']
        known = [r for r in rids if r in nodes]
        if len(known) * 2 < len(rids):
            continue
        names = {nodes[r].get('layer') or '地面' for r in known}
        lower = sorted((n for n in names if n.startswith(LOWER_LAYERS)),
                       key=lambda n: next(i for i, w in enumerate(LOWER_LAYERS) if n.startswith(w)))
        upper = sorted(n for n in names if n != '地面' and n not in lower)
        z_of = {n: -(i + 1) for i, n in enumerate(lower)}
        z_of.update({n: i + 1 for i, n in enumerate(upper)})
        z_of['地面'] = 0
        pos, used = {}, set()
        for r in known:
            n = nodes[r]
            layer = n.get('layer') or '地面'
            pos[r] = (n['x'], n['y'], z_of[layer], layer)
            used.add((n['x'], n['y'], z_of[layer]))
        left = [r for r in rids if r not in pos]
        while left:
            progress = False
            for r in list(left):
                links = [(d, t) for d, t in rooms[r]['exits'].items() if t in pos]
                links += [(d, f) for f in pos for d, t in rooms[f]['exits'].items() if t == r]
                if not links:
                    continue
                d, t = links[0]
                x, y, z, layer = pos[t]
                dx, dy = STEP.get(d, (1, 0))
                if rooms[r]['exits'].get(d) == t:   # 從 r 往 d 到 t：r 在 t 的反方向
                    dx, dy = -dx, -dy
                spot = next(((x + dx * k, y + dy * k) for k in range(1, 20) if (x + dx * k, y + dy * k, z) not in used),
                            (x + dx, y + dy))
                pos[r] = (spot[0], spot[1], z, layer)
                used.add((spot[0], spot[1], z))
                left.remove(r)
                progress = True
            if not progress:
                break
        if left:
            continue   # 接不上的房間：整區沿用圖鑑自己的排法
        seen = set()
        for r in rids:
            x, y, z, layer = pos[r]
            rooms[r]['_static'] = ((x, y, z), layer, (x, y, z) in seen)
            seen.add((x, y, z))


def replica_of(iid, items_by_id):
    """唯一物品的 replica_ob（被取走後的替代品）路徑；沒有或解析不了就回傳 None。"""
    it = items_by_id.get(iid)
    if not it:
        return None
    code = bc.strip_comments(bc.read(ROOT / it['file']))
    m = re.search(r'set\(\s*"replica_ob"\s*,\s*(.+?)\s*\)\s*;', code)
    return bc.resolve(m.group(1), iid) if m else None


def main(out):
    data = bc.collect()
    rooms, npcs = data['rooms'], data['npcs']
    reach = reachable(rooms) - bc.MAP_HIDE
    items_by_id = {}
    for kind in ('weapons', 'armors', 'items'):
        for it in data[kind]:
            it['kind_tab'] = kind
            items_by_id[it['id']] = it

    # ---- NPC：放在走得到的房間裡
    npc_rooms = {}
    for rid in sorted(reach):
        for p, n in rooms[rid]['objects'].items():
            if p in npcs:
                npc_rooms.setdefault(p, []).append([rid, n if isinstance(n, int) else 1])
    hidden_skills = puzzle_skills()
    extra = {}
    for nid in npc_rooms:
        code = bc.strip_comments(bc.read(ROOT / npcs[nid]['file']))
        goods = bc.path_mapping(bc.set_value(code, 'merchandise'), nid)
        teaches = taught_skills(code)
        # 會傳授解謎武功的 NPC，拜師本身就是謎題的一部分：整份傳授清單都不公開。
        if any(s in hidden_skills for s in teaches):
            teaches = []
        extra[nid] = {
            'faction': faction_of(code),
            'teaches': teaches,
            'sells': [p for p in goods if p in items_by_id],
            'draws': prize_list(code, items_by_id),
        }

    # ---- 物品：房間地上、NPC 身上、商店
    item_src = {}
    def add_src(iid, kind, ref):
        if iid in items_by_id:
            item_src.setdefault(iid, []).append([kind, ref])
    for rid in sorted(reach):
        for p, n in rooms[rid]['objects'].items():
            if p not in npcs:
                add_src(p, 'room', rid)
    for nid in npc_rooms:
        for e in npcs[nid]['equip']:
            add_src(e['path'], 'npc', nid)
            # 唯一物品被玩家拿走後，NPC 重生時改拿的替代品（replica_ob，例如風泉之劍 -> 逐風刃）也算 NPC 身上的東西。
            rep = replica_of(e['path'], items_by_id)
            if rep:
                add_src(rep, 'npc', nid)
        for p in extra[nid]['sells']:
            add_src(p, 'shop', nid)
        for p, _n in extra[nid]['draws']:
            add_src(p, 'draw', nid)
    # 方士煉製的丹藥（有 query_heat_product 的成品）：沒有地方賣也要列出效果，但不顯示價格（使用者指示，2026-11-14）
    for f in sorted((MUD / 'obj' / 'alchemist').glob('*.c')):
        if 'query_heat_product' in bc.read(f):
            add_src('/' + str(f.relative_to(MUD)).removesuffix('.c'), 'craft', None)

    # ---- 技能：NPC 傳授、書籍研讀
    skill_by_code = {s['code']: s for s in data['skills']}
    lineage = skill_lineage()
    growth = attr_growth_table()
    growth_doc = load_skill_growth()
    spell_doc = load_spells()
    help_doc = load_help()
    teach_of, book_of = {}, {}
    for nid in npc_rooms:
        for s in extra[nid]['teaches']:
            teach_of.setdefault(s, []).append(nid)
    # 書籍的 study 欄位是 [中文名稱, 上限]；英文代碼要從原始碼再取一次
    for iid in item_src:
        it = items_by_id[iid]
        if it.get('study'):
            code = bc.strip_comments(bc.read(ROOT / it['file']))
            for k, _ in bc.mapping_pairs(bc.set_value(code, 'content')):
                if k not in hidden_skills:
                    book_of.setdefault(k, []).append(iid)

    # ---- 門派
    factions = []
    for f in load_factions():
        if f['master'] not in npc_rooms:
            continue
        code = extra[f['master']]['faction']
        factions.append({**f, 'code': code})

    # ---- 編號：不把檔案路徑放進網頁
    ids = {}
    def nid_of(prefix, key):
        if key not in ids:
            ids[key] = f'{prefix}{len([k for k in ids if ids[k].startswith(prefix)]) + 1}'
        return ids[key]
    for rid in sorted(reach):
        nid_of('r', rid)
    for n in sorted(npc_rooms):
        nid_of('n', n)
    for i in sorted(item_src):
        nid_of('i', i)
    skill_codes = sorted(set(teach_of) | set(book_of))
    skill_codes = [c for c in skill_codes if c in skill_by_code or bc.zh(c) != c]
    for c in skill_codes:
        nid_of('s', c)
    for i, f in enumerate(factions):
        f['id'] = f'f{i + 1}'

    def text(s):
        return (s or '').rstrip('\n')

    # 地圖
    areas = []
    start_area = rooms[START]['areaKey']
    for a in sorted(data['areas'], key=lambda a: a['key'] != start_area):  # 出生地所在區域排第一
        rs = [r for r in a['rooms'] if r in reach]
        if rs:
            areas.append({'key': a['key'], 'name': a['name'], 'rooms': [ids[r] for r in rs], 'rids': rs})
    apply_static_map(areas, rooms, ids)
    for a in areas:
        del a['rids']
    out_rooms = {}
    for rid in reach:
        r = rooms[rid]
        objs = r['objects']
        out_rooms[ids[rid]] = {
            'short': r['short'], 'long': text(r['long']),
            'pos': r['_static'][0] if '_static' in r else r.get('pos', (0, 0, 0)),
            'layer': r['_static'][1] if '_static' in r else r['layer'],
            'stacked': bool(r.get('_static', (0, 0, False))[2]),
            'exits': {DIR_ZH.get(d, d): ids[t] for d, t in r['exits'].items() if t in reach},
            'ud': [d for d in ('up', 'down') if d in r['exits']],
            'npcs': [[ids[p], n if isinstance(n, int) else 1] for p, n in objs.items() if p in npc_rooms],
            'items': [[ids[p], n if isinstance(n, int) else 1] for p, n in objs.items() if p in item_src],
        }

    # 門派代碼 -> 門派編號（NPC 所屬門派）
    fac_by_code = {f['code']: f['id'] for f in factions if f['code']}
    fac_by_master = {f['master']: f['id'] for f in factions}

    out_npcs = {}
    for n, rlist in npc_rooms.items():
        src = npcs[n]
        ex = extra[n]
        out_npcs[ids[n]] = {
            'name': src['name'], 'title': src.get('title'), 'ids': src.get('ids', [])[:1], 'long': text(src['long']),
            'rooms': [[ids[r], c] for r, c in rlist], 'wander': src.get('wander', False),
            'equip': [[ids[e['path']], e['use']] for e in src['equip'] if e['path'] in item_src],
            'sells': [ids[p] for p in ex['sells']],
            'draws': [[ids[p], n] for p, n in ex['draws']],
            'teaches': [ids[s] for s in ex['teaches'] if s in ids],
            'faction': fac_by_master.get(n) or fac_by_code.get(ex['faction']),
        }

    # 商店售價：一般商店照物品價值；繼承 pill_vendor 的 NPC 依丹藥階級或個別倍數加價（同 obj/alchemist/pill_vendor.c）
    pv = bc.strip_comments(bc.read(MUD / 'obj/alchemist/pill_vendor.c'))
    grade_markup = {int(k): int(v) for k, v in re.findall(r'(\d+)\s*:\s*(\d+)', pv.split('GRADE_MARKUP')[1].split(';')[0])}
    file_markup = {k: int(v) for k, v in re.findall(r'"([^"]+)"\s*:\s*(\d+)', pv.split('FILE_MARKUP')[1].split(';')[0])}

    def shop_price_text(it):
        code = bc.strip_comments(bc.read(ROOT / it['file']))
        v = bc.set_int(code, 'value')
        if v is None:
            v = bc.set_int(code, 'base_value')
        if not v:
            return None
        path = '/' + str((ROOT / it['file']).relative_to(MUD)).removesuffix('.c')
        prices = set()
        for kind, nid in item_src[it['id']]:
            if kind != 'shop':
                continue
            rate = 1
            if 'pill_vendor' in bc.read(ROOT / npcs[nid]['file']):
                grade = bc.set_int(code, 'pill_grade')
                rate = file_markup.get(path) or grade_markup.get(grade) or 1
            prices.add(v * rate)
        if not prices:
            return None
        lo, hi = min(prices), max(prices)
        return bc.money_text(lo) if lo == hi else bc.money_text(lo) + '～' + bc.money_text(hi)

    def item_out(it):
        o = {'id': ids[it['id']], 'name': it['name'], 'ids': it.get('ids', [])[:1], 'long': text(it['long']),
             'value': it.get('value'), 'weight': it.get('weight'),
             'flags': [f for f in it.get('flags', []) if f != '可研讀'],
             'src': [[k, ids[ref]] if ref is not None else [k, None] for k, ref in item_src[it['id']]]}
        # 丹藥：商店有賣的顯示商店售價，沒賣的不顯示價格（使用者指示，2026-11-14；方士藥鋪櫃台不算商店）
        if it.get('cat') == '丹藥':
            o['value'] = shop_price_text(it)
        if it['kind_tab'] == 'weapons':
            o['kind'] = it['kind']
            o['usages'] = [{'skill': u['skill'], 'dmg': u.get('dmg')} for u in it['usages']]
            o['traits'] = {k: [[a, v] for a, v, _ in l] for k, l in it['traits'].items()}
        elif it['kind_tab'] == 'armors':
            o['slot'] = it['slot']
            o['traits'] = {k: [[a, v] for a, v, _ in l] for k, l in it['traits'].items()}
        else:
            o['cat'] = it['cat']
            if it.get('effects'):
                o['effects'] = it['effects']
            if it.get('study'):
                o['study'] = [ids[k] for k in book_of if it['id'] in book_of[k] and k in ids]
        return o

    out_items = {k: [item_out(it) for it in data[k] if it['id'] in item_src] for k in ('weapons', 'armors', 'items')}
    # 產生時會擲詞綴的武器（程式裡呼叫 roll_affix 的）
    for it, o in zip([it for it in data['weapons'] if it['id'] in item_src], out_items['weapons']):
        if 'roll_affix(' in bc.read(ROOT / it['file']):
            o['affix'] = True

    out_skills = []
    for c in skill_codes:
        s = skill_by_code.get(c) or {}
        if not s.get('file') and skill_by_code.get(c.replace(' ', '_'), {}).get('file'):
            s = dict(skill_by_code[c.replace(' ', '_')], name=s.get('name') or bc.zh(c))  # 只有載入入口檔的技能
        attrs, pools = skill_effects(s.get('file'))
        if c in growth:
            attrs = [growth[c]] + attrs
        lin = lineage.get(c)
        teachers = teach_of.get(c, [])
        facs = sorted({out_npcs[ids[t]]['faction'] for t in teachers if out_npcs[ids[t]]['faction']})
        cat = (lin[1] if lin else '') or s.get('cat') or ''
        cat = TYPE_ZH.get(cat, cat)
        if cat == '指令技能':
            cat = '技藝'
        moves, art_desc = art_info(s.get('file'))
        desc = art_desc or clean_desc(s.get('desc'), s.get('name') or bc.zh(c))
        basic = c in BASIC_SKILLS or c.startswith(('secondhand ', 'twohanded '))
        if basic:
            cat = '基本技能'
        elif not cat:
            # 沒有登記分類的武功：看它能裝在哪一項基本技能上（例如內功）
            usage = skill_usage(s.get('file'))
            cat = USAGE_ZH.get(usage, '') if usage else ''
        gd = growth_doc.get(c, {})
        entry = gd.get('entry') or f'{entry_level(s.get("file"))} 級'
        if re.fullmatch(r'\d+', entry):
            entry += ' 級'
        # 歸屬：寫門派名稱就歸到那個門派；寫職業名稱則顯示「某某專屬」
        owner, excl = gd.get('owner', ''), ''
        if owner:
            fid = next((f['id'] for f in factions if f['name'] == owner), None)
            if fid:
                facs = [fid]
            else:
                facs, excl = [], owner + '專屬'
        attr_text = gd.get('attrs') or (f'每練到 5 的倍數有機會提升{ATTR_ZH[growth[c]]} 1 點。'
                                        if growth.get(c) in ATTR_ZH else '')
        out_skills.append({
            'entry': entry, 'poolText': gd.get('pools', ''), 'attrText': attr_text,
            'spellNote': spell_doc.get(c, {}).get('note', ''), 'spells': spell_doc.get(c, {}).get('list', []),
            'id': ids[c], 'name': s.get('name') or bc.zh(c), 'cat': cat, 'basic': basic,
            'desc': desc,
            'attrs': list(dict.fromkeys(ATTR_ZH.get(a, a) for a in attrs if a in ATTR_ZH)),
            'pools': list(dict.fromkeys(POOL_ZH[p] for p in pools if p in POOL_ZH)),
            'teachers': [ids[t] for t in teachers], 'books': [ids[b] for b in book_of.get(c, []) if b in ids],
            'factions': facs, 'excl': excl, 'moves': moves, 'help': help_doc.get(c),
        })
    # 單一門派的武功依門派排在前面，各派共通的基本功夫與書上學得到的放後面。
    fac_order = {f['id']: i for i, f in enumerate(factions)}
    out_skills.sort(key=lambda s: (s['basic'] or len(s['factions']) != 1, fac_order.get((s['factions'] or [''])[0], 99),
                                   s['basic'], not s['excl'], s['cat'], s['name']))

    basic_ids = {k['id'] for k in out_skills if k['basic']}
    out_factions = []
    for f in factions:
        masters = [ids[f['master']]]
        skills = [ids[s] for s in extra[f['master']]['teaches'] if s in ids]
        # 歸屬於本門、但不是掌門親傳的武功（例如竹上經心法由大弟子傳授）
        skills += [k['id'] for k in out_skills if k['factions'] == [f['id']] and k['id'] not in skills]
        # 各門派不列基本功夫（使用者指示，2026-12-14）
        skills = [k for k in skills if k not in basic_ids]
        out_factions.append({'id': f['id'], 'name': f['name'], 'cls': f['cls'], 'entry': f['entry'], 'intro': f['intro'],
                             'masters': masters, 'members': [k for k, v in out_npcs.items() if v['faction'] == f['id']],
                             'skills': skills})

    pdata = {
        'areas': areas, 'rooms': out_rooms, 'npcs': out_npcs, 'factions': out_factions, 'skills': out_skills,
        'weapons': out_items['weapons'], 'armors': out_items['armors'], 'items': out_items['items'],
        'attrCalc': attr_calc_data(skill_by_code), 'levelCalc': level_calc_data(), 'weaponKinds': bc.WEAPON_KIND, 'slots': bc.SLOT, 'affixes': load_affixes(), 'story': load_story(),
        'counts': {'rooms': len(out_rooms), 'areas': len(areas), 'npcs': len(out_npcs), 'factions': len(out_factions),
                   'skills': len(out_skills), 'weapons': len(out_items['weapons']), 'armors': len(out_items['armors']),
                   'items': len(out_items['items'])},
    }
    blob = json.dumps(pdata, ensure_ascii=False, separators=(',', ':')).replace('</', '<\\/')
    html = bc.read(TEMPLATE).replace('/*__CODEX_DATA__*/null', blob, 1)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(html, encoding='utf-8')
    print(json.dumps(pdata['counts'], ensure_ascii=False), '->', out)


if __name__ == '__main__':
    main(Path(sys.argv[1]) if len(sys.argv) > 1 else OUT)
