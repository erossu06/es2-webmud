#!/usr/bin/env python3
"""青邪（青邪宮區域）設計表 docs/maps/青邪.xlsx → docs/maps/qingxie_design.json 與 docs/AREA_CHIN.md。

只讀設計表、整理連線與敘述清單；不產生遊戲檔案。設計表格式：左邊是格子地圖（格子代號＝欄字母＋列號，一格兩欄兩列，
中間夾的是連線符號），右邊 AD～AI 欄是房間表（格子、房名、敘述、NPC）。執行：python3 tools/build_qingxie_design.py
"""
import json
import re
from pathlib import Path

import openpyxl
from openpyxl.utils import column_index_from_string as ci

ROOT = Path(__file__).resolve().parents[1]
XLSX = ROOT / 'docs' / 'maps' / '青邪.xlsx'
OUT_JSON = ROOT / 'docs' / 'maps' / 'qingxie_design.json'
OUT_MD = ROOT / 'docs' / 'AREA_CHIN.md'
DIR = 'd/chin'

OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east', 'northeast': 'southwest',
       'southwest': 'northeast', 'northwest': 'southeast', 'southeast': 'northwest',
       'eastup': 'westdown', 'westdown': 'eastup', 'eastdown': 'westup', 'westup': 'eastdown',
       'northup': 'southdown', 'southdown': 'northup', 'southup': 'northdown', 'northdown': 'southup',
       'up': 'down', 'down': 'up'}
TOK = {'eu': 'eastup', 'wd': 'westdown', 'wu': 'westup', 'ed': 'eastdown', 'su': 'southup', 'nd': 'northdown',
       'nu': 'northup', 'sd': 'southdown'}


def cell_xy(code):
    m = re.fullmatch(r'([A-Z]+)(\d+)', code)
    return ci(m.group(1)), int(m.group(2))


# ───────────── 新寫的敘述（Claude 草稿，待使用者確認） ─────────────
NEW = {
    'H24': '木板鋪成的長廊靜悄悄的，腳步踩上去便有輕輕的迴響，兩側一扇扇房門緊閉，門縫裏飄出淡淡的檀香味。廊壁上掛著幾盞罩了紗的油燈，把人影拉得又細又長，比起樓下的熱鬧，這裡多了幾分清冷。',
    'R26': '窄窄的過道被往來的腳步磨得發亮，牆根堆著幾只洗淨的木盆與竹籠，空氣裏混著蒸籠的熱氣與皂角的清味。遠處隱隱傳來碗碟碰撞的叮噹聲，一陣緊過一陣，想來前頭正忙著備膳。',
    'R28': '過道走到這頭漸漸安靜下來，牆上的粉漆斑駁剝落，露出底下深色的磚。這一帶多是安置外來賓客的側房，門板厚實，隔著門隱約能聽見低低的說話聲，卻聽不真切在談些什麼。',
    'L30': '這條通道比正廊窄了許多，兩側壁上的壁畫只畫到一半便斷了，剩下的牆面空著，留著刷子掃過的淡淡痕跡。燈火稀疏，油煙味裏夾著一股顏料的氣味，像是不久前有人在附近作過畫。',
    'L32': '通道由硬紅杉木鋪成，踩上去發出沉沉的聲響，頭頂懸著一盞盞銅燈，把牆上的青龍壁畫映得鱗甲分明。比起正廊的氣派，這裡人跡少了許多，只剩燈芯燃燒時偶爾爆出的輕響。',
    'F42': '山路到這裡忽然開闊起來，腳下的碎石漸漸讓位給細密的青草，草浪此起彼伏，帶來泥土與野花混雜的氣息。遠處隱隱傳來牲口的嘶鳴與鳥雀的啼叫，一道被踩出來的小徑沒入了草叢深處。',
    'H44': '小路在這裡漸漸收窄，兩旁的灌木爬滿了牆根，枝葉間漏下碎碎的光斑。腳下的泥土被來往的行人踩得結實，依稀還能看見幾道深深淺淺的車轍，一直蜿蜒到看不見的地方。',
    'J44': '路旁立著一塊被歲月磨得發白的界石，字跡早已模糊不清。幾株野菊從石縫裏鑽出來，細細小小的黃花擠成一團，在這荒僻的路邊顯得格外倔強；偶有一兩聲吆喝，隨風從遠處飄來。',
    'R44': '一個簡陋的小攤子倚著路邊搭起，竹棚下擺著幾張矮桌，茶香與炊餅的熱氣混在一起，引得趕路的人紛紛駐足。吆喝聲、討價聲此起彼落，擠在桌邊歇腳的江湖客一個挨著一個，熱鬧得很。',
    'T44': '這是一塊被踩得結實的空地，十來輛人力車並排停在樹蔭下，車伕們三三兩兩地蹲在車旁歇著。轅木上的漆早被磨得斑駁，車輪邊沾著各地的泥土，可見這些車子都跑過不少遠路。',
    'R46': '一條被車輪壓出深溝的黃土路，路面坑坑窪窪，兩旁雜草叢生。偶有行人揹著行囊匆匆而過，鞋底揚起的塵土久久不散，倒顯出這條路比山腳下的廣場要安靜冷清得多。',
    'T48': '黃土路在這裡拐了個彎，路面被往來的馬蹄踏得鬆軟，空氣裏帶著牲口的氣味與乾草的微香。路邊的野草長得比膝蓋還高，草尖低垂，一點聲息也沒有，只有遠處隱約傳來車輪的轆轆聲。',
    'V48': '路到這裡忽然寬了一些，地上留著深深的車轍與雜亂的馬蹄印，幾處還散落著零星的草料。一股混著汗水與乾草的味道飄在空氣裏，看來這是歇腳換馬的地方，往來的行旅都要在此停上一停。',
    'V46': '一輛結實的大馬車停在路中央，車身漆成暗褐色，車篷用厚厚的油布罩著，邊角已被風塵磨得發白。拉車的馬安靜地低著頭嚼著草料，馬蹄偶爾輕刨著地面，車轅上的銅鈴也跟著叮噹作響。',
    'L50': '洞壁愈往裏愈窄，濕冷的石面上凝著一層細密的水珠，腳下偶爾踢到一兩塊碎石，空洞的回聲便在黑暗裏滾出老遠。濃重的青霉味沉沉地壓在鼻尖，岔開的狹縫似乎通往更深更暗之處。',
    'R14': '後院在這裡塌陷成一片低窪，終年積著濕泥，踩上去咕嘰作響，泥面上冒著零星的氣泡，帶出一股悶悶的腥氣。塘邊的草被啃得短短的，泥地裏深深淺淺印著一排排蹄印，看來常有大牲口來此打滾。',
    # 後院：設計表要求「兩行就行，第二行最少要過 15 字」
    'J14': '荒廢的後院雜草長得比人還高，斷了半截的磚牆圍著一口早已乾涸的水缸，缸底積滿了枯葉與碎瓦，連蟲鳴都稀稀落落。',
    'L14': '牆角堆著幾口朽壞的木箱，箱縫裏鑽出野草，蜘蛛網從簷下一路垂到地面，四下靜得連自己的腳步聲都聽得清清楚楚。',
    'N14': '院中的石板縫隙爬滿青苔，幾棵枯樹歪歪斜斜地立著，枝椏上掛著殘葉，彷彿隨時都會掉下來，更添了幾分荒涼。',
    'P14': '一堵坍了半邊的矮牆橫在院裏，磚石散落一地，縫隙間長出倔強的野蒿，這裡像是被人遺忘了許久，什麼聲息也沒有。',
    'T14': '破舊的石磨斜倚在牆邊，磨盤上積著厚厚的塵土，一旁的雜草被踩出一道淺淺的痕跡，不知是人還是野獸走過。',
    'V14': '此地荒涼得出奇，地上散落著斷裂的瓦片與鏽蝕的鐵器，幾叢不知名的野草在牆根下瘋長，散發著淡淡的苦味。',
    'X14': '高聳的土牆擋住了視線，牆面被歲月剝蝕得斑斑駁駁，牆根下積著厚厚一層枯葉，踩上去沙沙作響，荒涼得讓人心裏發毛。',
}
TWO_LINE = {'J14', 'L14', 'N14', 'P14', 'T14', 'V14', 'X14'}


# ───────────── 讀設計表 ─────────────
def load():
    ws = openpyxl.load_workbook(XLSX).active
    grid = {}
    for row in ws.iter_rows(min_col=1, max_col=ci('AC'), max_row=60):
        for c in row:
            if c.value is not None:
                grid[(c.column, c.row)] = str(c.value).strip()
    cells = {}
    for (c, r), v in grid.items():
        if re.fullmatch(r'[A-Z]+\d+', v):
            cells[v] = (c, r)
    # 房間表
    table = {}
    for r in range(1, 80):
        code = ws.cell(r, ci('AD')).value
        if code is None:
            continue
        table[r] = dict(code=str(code).strip(), name=(ws.cell(r, ci('AE')).value or '').strip(),
                        text=ws.cell(r, ci('AF')).value or '', npc=ws.cell(r, ci('AI')).value or '')
    return grid, cells, table


def links(grid, cells):
    """從連線符號找出房間之間的連線：(a, 方向, b)。回傳 (一般連線, 指令連線)。"""
    at = {v: k for k, v in cells.items()}
    edges, special = [], []
    for (c, r), v in grid.items():
        if re.fullmatch(r'[A-Z]+\d+', v):
            continue
        if v == '─':
            a, b = at.get((c - 1, r)), at.get((c + 1, r))
            if a and b:
                (special if (a, b) in (('H12', 'J12'),) else edges).append((a, 'east', b))
        elif v == '|':
            a, b = at.get((c, r - 1)), at.get((c, r + 1))
            if a and b:
                (special if (a, b) == ('Z12', 'Z14') else edges).append((a, 'south', b))
        elif '／' in v or '＼' in v:
            slash = '／' if '／' in v else '＼'
            if slash == '／':
                p, q = at.get((c + 1, r - 1)), at.get((c - 1, r + 1))   # 右上、左下
            else:
                p, q = at.get((c - 1, r - 1)), at.get((c + 1, r + 1))   # 左上、右下
            if not (p and q):
                continue
            toks = [t for t in re.split(r'[／＼\s]+', v) if t]
            if len(toks) == 2:                                       # 有標方向：eu／wd 之類
                for t in toks:
                    d = TOK[t]
                    # 依方向決定從哪一端出發
                    up_end = p if slash == '／' else p     # p＝上方那一端
                    x_p, y_p = cell_xy(p)
                    x_q, y_q = cell_xy(q)
                    if d[0] in 'ew':
                        src, dst = (p, q) if (('east' in d) == (x_p < x_q)) else (q, p)
                    else:
                        src, dst = (p, q) if (('south' in d) == (y_p < y_q)) else (q, p)
                    edges.append((src, d, dst))
            else:
                x_p, y_p = cell_xy(p)
                x_q, y_q = cell_xy(q)
                dx = 'east' if x_q > x_p else 'west'
                dy = 'south' if y_q > y_p else 'north'
                edges.append((p, dy + dx, q))
        elif re.fullmatch(r'(nu|sd|eu|wd|wu|ed|su|nd)\s*\|\s*(nu|sd|eu|wd|wu|ed|su|nd)', v):
            a, b = at.get((c, r - 1)), at.get((c, r + 1))
            toks = re.split(r'\s*\|\s*', v)
            for t in toks:
                d = TOK[t]
                src, dst = (a, b) if d in ('southdown', 'southup') else (b, a)
                edges.append((src, d, dst))
    # 直接標了方向的連線已經有兩個方向（各出現一次），去掉重複
    seen, out = set(), []
    for a, d, b in edges:
        k = frozenset([(a, d), (b, OPP[d])])
        if k in seen:
            continue
        seen.add(k)
        out.append((a, d, b))
    return out, special


# ───────────── 敘述整理與排版 ─────────────
NO_LINE_START = '﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…'


def wrap(s, width=70, first=4):
    lines, out, n, prev = [], ' ' * first, first, 0
    for ch in s:
        w = 2 if len(ch.encode()) > 1 else 1
        if ch == '\n':
            if prev > 1:
                continue
            ch = ' '
        prev = w
        if (w > 1 or ch == ' ') and n + w > width and ch not in NO_LINE_START:
            lines.append(out)
            out, n = '', 0
        if ch == ' ' and n == 0:
            continue
        out += ch
        n += w
    lines.append(out)
    return lines


def join_lines(text):
    out = ''
    for l in [x.strip() for x in text.split('\n')]:
        if not l:
            continue
        if out and out[-1].isascii() and not l[0].isascii():
            out += ' ' if out[-1] not in ' ' else ''
        out += l
    return out


FEATURE_START = ('look ', 'touch ', 'enter ', 'roll ', 'immerse ', 'jump ', 'out ', 'u 連往', '(當鋪')


def split_text(raw):
    """設計表敘述 → (主敘述, 尾行[詩句], 特殊功能行[])。"""
    lines = raw.split('\n')
    main, feats, note = [], [], ''
    mode = 'main'
    for l in lines:
        s = l.strip()
        if mode == 'main':
            if s.startswith('(當鋪'):
                note = s
                continue
            if s == '' and main:
                mode = 'after'
                continue
            if s.startswith(FEATURE_START):
                mode = 'feat'
                feats.append(s)
                continue
            if s:
                main.append(l)
        elif mode == 'after':
            if s:
                feats.append(s)
        else:
            if s:
                feats.append(s)
    return main, feats, note


ART = None


def gate_art():
    rows = [' ' * 23 + '◢' + '█' * 15 + '◣', ' ' * 27 + '███' + ' ' * 14 + '███', '  ' + '┌─┐  ' * 9 + '┌─┐', '─┘□└' * 10]
    cen = ['╭' + '═' * 10 + '╮', '║    ╲        ╱    ║', '║     │  青  │     ║', '║   ◎│  邪  │◎   ║', '║     │  宮  │     ║', '║     │      │     ║']
    tw = ['┌' + '─' * 7 + '┐', '│' + ' ' * 14 + '│', '│   威鎮九域   │', '│    惡殘天    │', '│' + ' ' * 14 + '│', '└' + '─' * 7 + '┘']
    tw2 = [tw[0], tw[1], '│   氣撼四方   │', '│    螻蟻地    │', tw[4], tw[5]]
    for k in range(6):
        if k % 2 == 0 or k == 5:
            l, r, l2, r2 = '▇ ▇', '▇▇ ', ' ▇▇', '▇ ▇'
        else:
            l, r, l2, r2 = ' ▇▇', '▇ ▇', '▇ ▇', '▇▇ '
        rows.append(l + tw[k] + r + cen[k] + l2 + tw2[k] + r2)
    return rows



# ───────────── 舊敘述的樣式統一（使用者指示，2026-12-08：比照現在各房間，全形標點、改錯字） ─────────────
TYPO = {'嘔心': '噁心', '神密': '神祕', '景像': '景象', '再你的兩邊': '在你的兩邊', '炙熱得感覺': '炙熱的感覺',
        '淡旦': '淡淡', '門主- 降天山 劉乙忘玄': '門主──降天山劉乙忘玄', '青邪宮主--': '青邪宮主──', '陰溼': '陰濕', '的的': '的'}


def norm(s):
    for a, b in TYPO.items():
        s = s.replace(a, b)
    s = re.sub(r'\s*\.{2,}\s*。?', '……', s)
    s = re.sub(r'\s*,\s*', '，', s)
    s = s.replace('!', '！').replace('?', '？')
    s = re.sub(r'\s*:\s*', '：', s)
    s = re.sub(r'"\s*(.+?)\s*"', r'「\1」', s)
    s = re.sub(r'\[\s*(.+?)\s*\]', r'「\1」', s)
    s = re.sub(r'\s+(?=[^\x00-\x7f])|(?<=[^\x00-\x7f])\s+', '', s)
    return s.strip()


# ───────────── NPC ─────────────
# 設計表 NPC 欄 → 現成檔案（None＝還沒做）
MADE = {
    '劉乙忘玄': ('d/chin/npc/liuye_the_master_of_grimace.c', 'copy'),
    '白齊': ('d/chin/npc/taoist_leader.c', 'copy'),
    '太陽狼草': ('d/chin/obj/sunwolf_herb.c', 'item'),
    '引水竹': ('d/chin/obj/bamboo.c', 'item'),
    '晏訌': ('d/chin/npc/yen_hong.c', 'move'),
    '上官小翠': ('d/chin/npc/senkun_tez.c', 'move'),
    '宇文嵐胥': ('d/chin/npc/yu_wen.c', 'move'),
    '正閒道長': ('d/chin/npc/taoist_master.c', 'move'),
    '邯逸山': ('d/chin/npc/island_master.c', 'move'),
    '劍客': ('d/npc/swordman.c', 'sword'),
    '任常恩': ('d/chin/npc/jen_commando.c', 'move'),
    '武官': ('d/chin/npc/lieutenant.c', 'move'),
    '賈秋雨': ('d/chin/npc/jia_qiu_yu.c', 'move'),
    '徐小惡': ('d/chin/npc/hsu_xiao_er.c', 'move'),
    '秦朝天': ('d/chin/npc/chin_chao_tian.c', 'move'),
    '劉尚民': ('d/chin/npc/liu_shang_min.c', 'move'),
    # 2026-12-10 依 docs/maps/八穴鬼徑與NPC.xlsx 新做
    '阿畋': ('d/chin/npc/fool_girl.c', 'new'),
    '採藥童': ('d/chin/npc/herb_child.c', 'new'),
    '小老鼠': ('d/chin/npc/tiny_mouse.c', 'new'),
    '老莫': ('d/chin/npc/mowen_cook.c', 'new'),
    '太乙觀道士': ('d/chin/npc/taiyi_taoist.c', 'new'),
    '盲眼漢子': ('d/chin/npc/blindman.c', 'new'),
    '上清觀道士': ('d/chin/npc/sonchin_taoist.c', 'new'),
    '雪白巨猿': ('d/chin/npc/huge_monkey.c', 'new'),
    '潘焦': ('d/chin/npc/pan_chao.c', 'new'),
    '黑衣衛': ('d/chin/npc/black_guard.c', 'new'),
    '紅衣衛': ('d/chin/npc/red_guard.c', 'new'),
    '青邪宮武士': ('d/chin/npc/chin_guard.c', 'new'),
    '老婆婆': ('d/chin/npc/old_woman.c', 'new'),
    '劉愾之': ('d/chin/npc/liu_kai_zhi.c', 'new'),
    '駱聲秋': ('d/chin/npc/ro_sen_chao.c', 'new'),
    '狻猊': ('d/chin/npc/nightmare_tiger.c', 'new'),
    '野馬': ('d/chin/npc/wild_horse.c', 'new'),
    '土撥鼠': ('d/chin/npc/marmot.c', 'new'),
    '小金鼠': ('d/chin/npc/golden_rat.c', 'new'),
}
# 設計表 NPC 欄沒有、另外指定位置的（使用者，2026-12-10）：帶刀衛在青邪宮地面巡邏；語小梅站在草原入口
EXTRA_NPC = {
    'N38': [('d/chin/npc/blade_guard.c', 3)],   # 紅衣衛（N40）北邊
    'P32': [('d/chin/npc/blade_guard.c', 2)],   # 潘焦（N32）東邊
    'R26': [('d/chin/npc/blade_guard.c', 2)],   # 正閒道長（T26）西邊
    'L42': [('d/chin/npc/blade_guard.c', 5)],   # 牌樓
    'J14': [('d/chin/obj/saffron.c', 2)],        # 後院的藏紅花（物品，可堆疊，使用者，2026-12-10）
    'L30': [('d/chin/npc/blade_man.c', 1)],     # 哭笑門通道的路人刀客（使用者，2026-12-10）
    'F42': [('d/chin/npc/yu_shao_me.c', 1)],    # 草原入口（25 格外，接草原那格）
    'T44': [('d/chin/npc/young_man.c', 1)],   # 廣場的人力車伕小鼠兒（老火由五堂鎮口產生，2026-12-12；檔案搬到青邪，2026-12-18）
    'L44': [('d/chin/npc/town_god.c', 1)],      # 舊貨商的城隍爺：鬼魂可報到（register）還陽（使用者，2026-12-17）
}
# 設計表寫在某格、實際改放別格的 NPC：名稱 → (原格, 新格)
# 秦朝天從驛馬車（V46）移到泥土路（V48），在車外叫囂，劉愾之的信任務串（使用者，2026-12-14）
NPC_MOVE = {
    '秦朝天': ('V46', 'V48'),
}
F12_NAME = '足少陰腎室-橫骨房'
F12_RAW = ('這裡便是哭笑門最為陰森恐怖的八穴鬼徑, 一個八角形的大廳, 八條看不到盡頭的漆黑小徑, 暗藍色的霧氣布滿了每條小徑的盡頭....。'
           '足少陰腎室之橫骨房, 八穴鬼徑第一大關, 傳說中武林最為忌諱的可怕禁地, 在這裡, 每一秒空氣中都充滿了肅殺的窒息氣氛! '
           '橫骨房中央的地板上映著一幅詭異的圖畫。')

# ───────────── 八穴鬼徑（docs/maps/八穴鬼徑與NPC.xlsx，使用者 2026-12-10） ─────────────
# 八間房一條路：照「正確出口」走到下一間，其他顯示的出口一律回第一間橫骨房（F12）；
# 第八間沒有正確出口；橫骨房的 south 回傳武廳 F14。網頁地圖八間疊在同一格（玩家固定顯示在中央）。
# 守關 NPC 可以直接通過（使用者，2026-12-10）。
MAZE_HEAD = ('這裡便是哭笑門最為陰森恐怖的八穴鬼徑, 一個八角形的大廳, 八條看不到盡頭的漆黑小徑, '
             '暗藍色的霧氣布滿了每條小徑的盡頭....。')
MAZE = [
    # (編號, 檔名, 房名, 敘述（MAZE_HEAD 之後）, 顯示的出口, 正確出口, [(NPC 檔, 數量)], 牆上刻字)
    (1, 'f12', '足少陰腎室-橫骨房', None, ['northwest', 'south', 'northeast'], 'northeast',
     [('chen_saou_yi', 1)], None),
    (2, 'maze2', '足少陰腎室-太赫房',
     '足少陰腎室之太赫房, 八穴鬼徑第二大關, 傳說中武林不朽戰魂「四大羅漢」駐守於此, 驚天動地的羅漢血陣, '
     '和無生命的可怕殺氣使太赫房成為八穴鬼徑最為可怖的人間煉獄!',
     ['west', 'east', 'south', 'north'], 'west', [('ton_ro_han', 1)], None),
    (3, 'maze3', '足少陰腎室-氣穴房',
     '足少陰腎室之氣穴房, 又稱掌跪房, 為八穴鬼徑第三大關! 你站在這, 竟感到一股完全不屬於八穴鬼徑裡的安祥氣息, '
     '四周響著喃喃低吟的大悲咒, 和一陣陣敲打木魚的聲音... 靠近你的一面牆上刻著:',
     ['southeast', 'south', 'southwest', 'north'], 'southeast', [('eaname_old_bonze', 1)],
     ['開        經        揭', '無  上  甚  深  微  妙  法', '百  千  萬  劫  難  遭  遇',
      '我  今  見  聞  得  受  持', '願  解  如  來  真  實  義', '老僧  二念']),
    (4, 'maze4', '足少陰腎室-四滿房',
     '你聽見一陣陣豪氣但又帶點尖銳的土寨歌聲迴繞在整個房間。四周裝置地氣派非凡, 一張虎眼紫鋼花雕椅, '
     '三張白額巨獅毯, 一面十尺黃大旗上頭印著勾血二字, 整間四滿房看起來, 竟像個山大王的華麗寨!',
     ['southeast', 'south', 'north', 'southwest'], 'north', [('wang_gi', 1)], None),
    (5, 'maze5', '足少陰腎室-中注房',
     '你見到這裡的擺設非常簡陋, 幾張小小的藤椅倒在木桌的桌腳, 一雙木筷斜斜插在木桌側面。木桌上竟還有一副文房四寶, '
     '四張白萱, 和一本天朝詞家顧臥笙的倣跡字帖。木桌旁有一個破舊的鐵籠。',
     ['southeast', 'northwest', 'northeast', 'southwest'], 'southwest', [('beili_chi_han', 1), ('duck', 2)], None),
    (6, 'maze6', '足少陰腎室-盲俞室',
     '這裡看起來像是一間小小的道觀, 四周都塗上了許多大大小小的太極圖樣, 中央的小圓茶几旁是一個棕色的劍套, '
     '茶几上的心字香正點燃著, 一陣陣心字香味傳到你的身旁, 你不禁感到有些暈眩...。',
     ['west', 'east', 'south', 'north'], 'east', [('secret_taoist', 1)], None),
    (7, 'maze7', '足少陰腎室-商曲室',
     '足少陰腎室商曲室，八穴鬼徑第七大關，據說此室內關著一隻千年妖物，凡擅入者無一生還 ... 你忽然感到一股難以忍受的熱浪迎面而來。',
     ['west', 'east', 'south', 'north'], 'south', [('fire_elephant', 1)], None),
    (8, 'maze8', '足少陰腎室-廉泉室',
     '足少陰腎室廉泉室，八穴鬼徑的最後一關，據說此室內有一個暗門可以通往八穴鬼徑的死牢。',
     ['west', 'northwest', 'north'], None, [('feng_qi_yu', 1)], None),
]


def maze_long(i):
    body = MAZE[i - 1][3]
    return norm(F12_RAW) if i == 1 else norm(MAZE_HEAD + body)


def maze_exits(i):
    """八穴鬼徑第 i 間的出口：正確方向到下一間，其他回橫骨房；橫骨房的 south 回傳武廳。"""
    _, f, _, _, shown, ok, _, _ = MAZE[i - 1]
    out = {}
    for d in shown:
        if d == ok:
            out[d] = MAZE[i][1]
        elif i == 1 and d == 'south':
            out[d] = 'f14'
        else:
            out[d] = 'f12'
    return out


SECRET = {'F14': ('north', 'F12')}     # 個人隱藏出口：N30 roll 筆筒後才看得見、走得過
SKIP = ('大黑熊', '小黑熊')      # 使用者決定不放（2026-12-08）


def parse_npc(raw):
    out = []
    for l in raw.split('\n'):
        l = l.strip()
        if not l:
            continue
        m = re.search(r'x\s*(\d+)\s*$|x(\d+)\b', l)
        n = int(m.group(1) or m.group(2)) if m else 1
        if any(k in l for k in SKIP):
            continue
        key = None
        for k in MADE:
            if k in l:
                key = k
                break
        out.append(dict(text=l, count=n, made=key))
    return out


LAYER = {}
for c in ('F24', 'H24', 'J24'):
    LAYER[c] = '二樓'
for c in ('F14', 'F16', 'H12', 'H14', 'J14', 'L14', 'N14', 'P14', 'R14', 'T14', 'V14', 'X14', 'Z14', 'Z12'):
    LAYER[c] = '地下'
LAYER['J12'] = '井底'

SPECIAL_ROOMS = {
    'H12': '指令 jump 古井 → J12（J12 的 up 回到 H12）',
    'J12': 'up 回 H12',
    'Z14': 'look 古牆、look 雜草（發現破洞）、enter 破洞 → Z12',
    'Z12': 'look 深綠色的霧氣、immerse 深綠色的霧氣（浸入後的效果設計表只寫了慘叫的敘述）、out 回 Z14',
    'N30': 'look 桃木桌、look 筆筒、roll 筆筒：個人讓 F14 的 north 出口顯現（效果持續到離線，重複下指令不消失）',
    'R14': 'look 爛泥塘（有老牛，可 whistle 叫牠）',
    'J48': 'look 綠沼、touch 綠沼 → 出現鬼臉蟾；擊殺後掉毒蛤肉（物品，不可食用）',
    'L44': '舊貨商（當鋪房間，非戰區）',
    'P24': 'up 通往二樓 H24（二樓走道 H24 的 down 回 P24）',
    'H24': 'down 回 P24；F24、J24 在二樓走道的兩側（網頁地圖以二樓層顯示）',
    'R20': 'down 通往地下的雜物倉 F16（沿用舊 log：貨倉中央有梯子；設計表沒畫連線）',
    'F16': 'up 回貨倉 R20',
    'F14': '隱藏的 north 出口（N30 roll 筆筒後才看得見；目的地設計表沒有）',
}


def main():
    grid, cells, table = load()
    edges, special = links(grid, cells)
    rooms = {}
    for r, t in table.items():
        code = t['code']
        if '-' in code:        # 「B32-J40 這25格」
            continue
        rooms[code] = dict(code=code, name=t['name'].replace(' -', '').strip(), raw=t['text'], npc_raw=t['npc'])
    # 草原 25 格
    grass = None
    for r, t in table.items():
        if t['code'].startswith('B32-J40'):
            grass = dict(name=t['name'], raw=t['text'], npc_raw=t['npc'])
    grass_cells = [c for c in cells if 'B' <= c[0] <= 'J' and len(c) == 3 and 32 <= int(c[1:]) <= 40 and cell_xy(c)[0] % 2 == 0]
    for gc in grass_cells:
        rooms[gc] = dict(code=gc, name='草原', raw=grass['raw'], npc_raw='', grass=True)
    # 設計表有、地圖上沒有的格子 → 報出來
    missing = [c for c in rooms if c not in cells]
    assert not missing, missing
    nogrid = [c for c in cells if c not in rooms]
    assert not nogrid, nogrid
    for c, r in rooms.items():
        r['xy'] = cells[c]
        r['layer'] = LAYER.get(c, '地面')
        r['file'] = '%s/%s.c' % (DIR, c.lower())
    # 出口
    ex = {c: {} for c in rooms}
    for a, d, b in edges:
        assert d not in ex[a], (a, d)
        ex[a][d] = b
        assert OPP[d] not in ex[b], (b, OPP[d])
        ex[b][OPP[d]] = a
    # 設計表沒畫、但敘述或舊 log 有的連線
    ex['R20']['down'] = 'F16'
    ex['F16']['up'] = 'R20'
    ex['P24']['up'] = 'H24'
    ex['H24']['down'] = 'P24'
    ex['J12']['up'] = 'H12'
    ex['Z12']['out'] = 'Z14'      # out 是一般出口（舊站枯井底的 up 也是出口）
    cmd = {'H12': {'jump 古井': 'J12'}, 'Z14': {'enter 破洞': 'Z12'}}
    # F14 隱藏出口的目的地：設計表沒有，這裡是 Claude 的假設（使用者同意開出口，2026-12-08）：舊 log 的橫骨房
    rooms['F12'] = dict(code='F12', name=F12_NAME, raw='', npc_raw='', xy=(ci('F'), 12), layer='地下',
                        file='%s/f12.c' % DIR, source='八穴鬼徑第一關（docs/maps/八穴鬼徑與NPC.xlsx）',
                        long=norm(F12_RAW), tail=[], feats=[], shop='', npc=[])
    ex['F12'] = {d: t.upper() for d, t in maze_exits(1).items()}
    # 敘述與描述
    for c, r in rooms.items():
        if c == 'F12':
            continue
        if c in NEW:
            r['source'] = '新寫'
            r['long'] = NEW[c]
            r['tail'] = []
            r['feats'] = []
            r['shop'] = ''
            continue
        if c == 'L42':
            r['source'] = '舊 log 還原（牌樓圖）'
            r['long'] = ''
            r['tail'] = gate_art()
            r['feats'] = []
            r['shop'] = ''
            continue
        main, feats, note = split_text(r['raw'])
        if c == 'N36':
            # 詩句另起行（舊畫面前面空 15 格），不算設計需求
            r['tail'] = [''] + [' ' * 15 + p for p in feats] + ['']
            feats = []
        else:
            r['tail'] = []
        r['source'] = '舊資料（設計表原文）' + ('，帶設計需求' if feats else '')
        r['long'] = norm(join_lines('\n'.join(main)))
        r['feats'] = feats
        r['shop'] = note
    # NPC
    for c, r in rooms.items():
        if c != 'F12':
            r['npc'] = parse_npc(r['npc_raw'])
    for name, (src, dst) in NPC_MOVE.items():
        moving = [n for n in rooms[src]['npc'] if n['made'] == name]
        rooms[src]['npc'] = [n for n in rooms[src]['npc'] if n['made'] != name]
        rooms[dst]['npc'] = rooms[dst]['npc'] + moving
    grass_npc = parse_npc(grass['npc_raw'])
    # 檢查
    probs = []
    for c, r in rooms.items():
        if not r['long'] and c != 'L42':
            probs.append(('沒有敘述', c))
        if c in TWO_LINE:
            w = wrap(r['long'])
            n2 = sum(2 if len(ch.encode()) > 1 else 1 for ch in w[-1].strip()) // 2
            if len(w) != 2 or n2 < 16:
                probs.append(('後院行數不符', c, len(w), n2))
        elif c in NEW:
            w = wrap(r['long'])
            n2 = sum(2 if len(ch.encode()) > 1 else 1 for ch in w[-1].strip()) // 2
            if not (3 <= len(w) <= 4) or n2 < 6:
                probs.append(('新寫行數不符', c, len(w), n2))
    return rooms, ex, cmd, edges, special, grass_npc, probs, cells, grid




def ascii_grid(cells, edges, special):
    xs = [c for c, r in cells.values()]
    ys = [r for c, r in cells.values()]
    x0, y0 = min(xs), min(ys)
    PW, PH = 8, 2
    W = ((max(xs) - x0) // 2) * PW + 6
    H = ((max(ys) - y0) // 2) * PH + 1
    cv = [[' '] * W for _ in range(H)]

    def pos(code):
        c, r = cells[code]
        return ((c - x0) // 2) * PW, ((r - y0) // 2) * PH

    def put(x, y, t):
        for i, ch in enumerate(t):
            if 0 <= y < H and 0 <= x + i < W:
                cv[y][x + i] = ch

    def link(a, b, ch_h='-', ch_v='|', ch_d=('/', '\\')):
        (xa, ya), (xb, yb) = pos(a), pos(b)
        if ya == yb:
            for x in range(min(xa, xb) + 3, max(xa, xb)):
                put(x, ya, ch_h)
        elif xa == xb:
            put(xa + 1, (ya + yb) // 2, ch_v)
        else:
            put((xa + xb) // 2 + 1, (ya + yb) // 2, ch_d[0] if (xb - xa) * (yb - ya) < 0 else ch_d[1])

    for a, d, b in edges:
        slope = d.endswith(('up', 'down'))
        link(a, b, *(('=', '!', ('*', '*')) if slope else ('-', '|', ('/', '\\'))))
    for a, b in ((x, y) for x, _, y in special):
        link(a, b, '~', '~', ('~', '~'))
    for code in cells:
        x, y = pos(code)
        put(x, y, code)
    return '\n'.join(''.join(r).rstrip() for r in cv)


NPC_NOTE = {
    'copy': '搬到 d/chin/npc/（moved_paths 已寫入；劉乙忘玄在這裡坐鎮，不再巡邏）',
    'item': '房間裡的物件（d/chin/obj/）：太陽狼草是生吞傷身的草藥，引水竹（Bamboo）容量 200 升',
    'move': '已從 custom/legacy_npc/ 搬到 d/chin/npc/，並寫入 moved_paths',
    'hold': '先不動、先不放（使用者決定，2026-12-08）',
    'new': '依 docs/maps/八穴鬼徑與NPC.xlsx 新做（2026-12-10）',
    'sword': '使用水嵐縣現成的劍客；已改成長劍（右手）、短劍（左手）、布衣（兩把劍產生時隨機擲詞綴）。兩區都有，已搬到 /d/npc/swordman.c 並寫入 moved_paths',
}


def write(rooms, ex, cmd, edges, special, grass_npc, probs, cells, grid):
    order = sorted(rooms, key=lambda c: (cell_xy(c)[1], cell_xy(c)[0]))
    J = []
    for c in order:
        r = rooms[c]
        J.append(dict(code=c, name=r['name'], file=r['file'], layer=r['layer'], source=r['source'], long=r['long'],
                      tail=r['tail'], exits=ex[c], commands=cmd.get(c, {}), feats=r['feats'], shop=r['shop'],
                      npc=[dict(text=n['text'], count=n['count'], made=n['made']) for n in r['npc']]))
    OUT_JSON.write_text(json.dumps(dict(note='由 tools/build_qingxie_design.py 自 docs/maps/青邪.xlsx 產生；草案',
                                        grass_npc=grass_npc, rooms=J), ensure_ascii=False, indent=1), encoding='utf-8')
    L, A = [], None
    A = L.append
    A('# 新區域：青邪宮（哭笑門、青邪草原、後山山洞）')
    A('')
    A('狀態：**已製作（2026-12-08，`d/chin/`）**；房間檔由 `tools/build_chin_area.py` 產生。來源：使用者提供的 Excel `docs/maps/青邪.xlsx`（格子地圖＋房間表）；')
    A('舊站路線整理見 `docs/maps/太乙觀至青邪宮路線.md`（log 與 Excel 的連線互相對過，走過的房間出口全部相符）。')
    A('使用者指示（2026-12-08）：**先不與主地圖連結**，先做地圖；已製作的 NPC 先放上，還沒做的之後再補強度、裝備。')
    A('資料檔 `docs/maps/qingxie_design.json`、本文件都由 `tools/build_qingxie_design.py` 產生；舊敘述已統一成全形標點並改正錯字。')
    A('')
    A('## 一、總覽')
    A('')
    A('- 房間 **%d 間**（草原 25 格共用同一段敘述）；連線 %d 條（設計表畫的線）＋ 指令出入 2 組 ＋ 設計表沒畫但舊 log 走過的樓梯／二樓入口各 1 組。' % (len(rooms), len(edges)))
    A('- 資料夾 `d/chin/`，檔名用格子代號小寫（例 `n40.c`）；`map/area` 為「青邪宮」。')
    A('- 圖層：地面（預設）、**二樓**（F24、H24、J24 同一層）、**地下**（雜物倉 F16、傳武廳 F14、庭院 H14、庭院盡頭 H12、後院 J14～X14、古牆 Z14、古牆內 Z12）、**井底**（J12）。')
    A('- 對外連結：後山 N56 往西南（southwest）接太乙觀叉路口 `/d/taiyi/fork`（2026-12-10）；草原等其他對外出口先不開。')
    A('')
    A('## 二、格子圖（照設計表；格子代號＝設計表的欄列）')
    A('')
    A('```')
    A(ascii_grid(cells, edges, special))
    A('```')
    A('')
    A('圖例：`-` `|` `/` `\\` 一般方向；`=` `!` `*` 帶 up／down 的方向（eastup、westdown、northup、southup…）；`~` 指令出入（jump 古井、enter 破洞）。')
    A('斜上／斜下的畫法依使用者 2026-12-05 的說明：eastup＝右上、westup＝左上、eastdown＝右下、westdown＝左下；northup＝正上、southdown＝正下；'
      'southup 畫左下、northdown 畫右上（這一對是暫定畫法，使用者同意，保留標記）。')
    A('')
    A('## 三、各房間出口')
    A('')
    A('「指令」欄是用指令進出的地方，不列在 exits。')
    A('')
    A('| 格子 | 房名 | 圖層 | 出口 | 指令 |')
    A('|---|---|---|---|---|')
    done_grass = False
    for c in order:
        r = rooms[c]
        if r.get('grass'):
            continue
        exs = '、'.join('%s→%s' % (d, t) for d, t in sorted(ex[c].items()))
        cm = '；'.join('%s→%s' % (k, v) for k, v in cmd.get(c, {}).items())
        A('| %s | %s | %s | %s | %s |' % (c, r['name'], r['layer'], exs, cm))
    gx = [c for c in order if rooms[c].get('grass')]
    A('| 草原 25 格 | 草原 | 地面 | %s | |' % '、'.join(gx))
    A('')
    A('草原 25 格（B、D、F、H、J 欄 × 32、34、36、38、40 列）是 5×5 的方格，上下左右相連；只有 F40 往南接草原入口 F42。')
    A('')
    A('## 四、特殊功能（設計表裡的指令與機關）')
    A('')
    A('| 房間 | 功能 |')
    A('|---|---|')
    for c, t in SPECIAL_ROOMS.items():
        A('| %s %s | %s |' % (c, rooms[c]['name'], t))
    A('')
    A('這些只有**移動類**（jump 古井、enter 破洞／out、樓梯）與 look 看東西會在第一版做；有效果的（immerse 浸入的效果、touch 綠沼出現鬼臉蟾、whistle 老牛、roll 筆筒開出口）請看第七節。')
    A('')
    A('## 五、NPC：已製作的先放上，還沒做的之後再補')
    A('')
    A('### 已有檔案的（會放進房間）')
    A('')
    A('| 房間 | NPC（設計表） | 現有檔案 | 處理 |')
    A('|---|---|---|---|')
    unmade = []
    for c in order:
        for n in rooms[c]['npc']:
            if n['made']:
                f, how = MADE[n['made']]
                A('| %s %s | %s | `%s` | %s |' % (c, rooms[c]['name'], n['text'].replace('|', '／'), f, NPC_NOTE[how] if how in ('share', 'ask', 'copy', 'move', 'item', 'sword', 'new') else ''))
            else:
                unmade.append((c, n['text']))
    A('')
    A('### 還沒做的（先不放，等您補強度、裝備）')
    A('')
    A('| 房間 | NPC／物品（設計表） |')
    A('|---|---|')
    for c, t in unmade:
        A('| %s %s | %s |' % (c, rooms[c]['name'], t.replace('|', '／')))
    for t in grass_npc:
        if not t['made']:
            A('| 草原 | %s |' % t['text'].replace('|', '／'))
    if not unmade and not [t for t in grass_npc if not t['made']]:
        A('| — | 設計表上的 NPC 都做好了（2026-12-10） |')
    A('')
    A('### 草原的動物與另外指定位置的 NPC（2026-12-10）')
    A('')
    A('| 位置 | NPC | 檔案 |')
    A('|---|---|---|')
    for t in grass_npc:
        if t['made']:
            A('| 草原 %s | %s | `%s` |' % (t['text'].split()[0], ' '.join(t['text'].split()[1:]), MADE[t['made']][0]))
    for c, lst in EXTRA_NPC.items():
        for f, n in lst:
            A('| %s %s | %s x%d | `%s` |' % (c, rooms[c]['name'], f.split('/')[-1][:-2], n, f))
    A('')
    A('- 狻猊、小金鼠只在草原（25 格）裡走動；青邪帶刀衛在青邪宮地面巡邏（不下地底、不進草原）。')
    A('- 雪白巨猿會保護邯逸山：主人被攻擊時一起出手。')
    A('- 踏天神牛（`old_ox.c`）在爛泥塘吹口哨（whistle）時出現，擊殺後留下老牛筋（目前沒有用途）；')
    A('  鬼臉蟾（`ghost_toad.c`）在綠沼摸一摸（touch）時出現，擊殺後留下毒蛤肉（不能吃）。')
    A('- 潘焦（N32）賣：太古塵包 x20、回陽五龍膏 x50（50 兩，貼 blott：形體 +5＋神農之術/20、氣 +30＋神農之術/2，停 1 tick）、')
    A('  藍涎刀 x2（價值改為 5000 兩）、苦退丹 x30（50 兩；精受傷扣掉的上限恢復 30、氣恢復 50，食物 +5、飲水 -30）、混元一氣袋 x2（1000 兩）、天清玉露 x10（一瓶 320 兩，共十口；每口飲水 +10、每種毒的發作次數各少 2 次，毒全解時顯示「你體內的毒性已盡數化去。」）、化屍粉 x5（一份 500 兩）。')
    A('- 劉愾之（V44）：有人進車廂就喝「是誰！大膽！」把人推回 V46；正在打鬥時不推。身上帶著寫給才丐的信。')
    A('- 設計表寫的 `umber_robe.c`、`black_mandarin_jacket.c` 不存在，劉愾之、駱聲秋先穿布衣（使用者，2026-12-10）。')
    A('')
    A('### 八穴鬼徑（`docs/maps/八穴鬼徑與NPC.xlsx`，2026-12-10）')
    A('')
    A('傳武廳 F14 的隱藏出口 north 進第一關橫骨房（F12）。每一關照「正確出口」走到下一關，其他出口一律回橫骨房；')
    A('第八關沒有正確出口；橫骨房的 south 回傳武廳。守關 NPC 不擋路，可以直接通過。網頁地圖八間疊在同一格（玩家固定在中央）。')
    A('第八關敘述提到通往死牢的暗門，死牢還沒設計（之後再做）。')
    A('')
    A('| 關 | 檔案 | 房間 | 顯示的出口 | 正確出口 | 守關 |')
    A('|---|---|---|---|---|---|')
    for n, f, name, _, shown, ok, npcs, _ in MAZE:
        A('| %d | `%s.c` | %s | %s | %s | %s |' % (n, f, name, '、'.join(shown), ok or '（無）',
                                               '、'.join('%s%s' % (x, '' if c == 1 else ' x%d' % c) for x, c in npcs)))
    A('')
    A('- 褰邵衣空身（太乙七絕套裝只有戒指有檔案，先都不放）；四尊銅羅漢是一位 NPC；')
    A('  慈顏除障手、行雲舞天腳、引神訣專案裡還沒有，二念老僧、百里七寒、上清觀道士先用基本功夫。')
    A('- 太炎魔象會施火咒（天師道法火術）；野獸強度只給精、氣，另外補了神讓牠能施咒。')
    A('')
    A('## 六、房間敘述（請確認；模擬遊戲 look 的排版）')
    A('')
    A('排版同遊戲：每行 70 寬、第一行空四格、標點不放行首。舊資料全文引用設計表原文（只把舊畫面的硬換行接起來、去掉行尾空白）；')
    A('設計表沒給的由 Claude 新寫。新寫的依 `ROOM_WRITING_GUIDE.md`：三～四行、最後一行至少六字；**後院依設計表要求兩行、第二行超過 15 字**。')
    A('')
    news = [c for c in order if rooms[c]['source'] == '新寫']

    def show(c):
        r = rooms[c]
        A('#### %s %s（`%s`，%s）' % (c, r['name'], r['file'].split('/')[-1], r['layer']))
        A('')
        A('來源：%s' % r['source'])
        A('')
        A('```')
        A('%s - ' % r['name'])
        if r['long']:
            L.extend(wrap(r['long']))
        L.extend(r['tail'])
        A('    這裡明顯的出口是 %s。' % ' 和 '.join(['、'.join(sorted(ex[c])[:-1]), sorted(ex[c])[-1]]) if len(ex[c]) > 1 else '    這裡唯一的出口是 %s。' % list(ex[c])[0])
        A('```')
        if r['feats']:
            A('')
            A('設計需求：' + '；'.join(r['feats']))
        if r['shop']:
            A('')
            A('設計需求：' + r['shop'])
        A('')

    A('### A. 新寫（%d 間，請先看這裡）' % len(news))
    A('')
    for c in news:
        show(c)
    A('### B. 牌樓圖（青邪宮 L42）')
    A('')
    show('L42')
    A('設計表只寫「圖式大門 請試著完整恢復」。舊 log 貼上後排版走樣，我依左右對稱、欄寬一致還原（▇、框線、◎ 都算 2 格；總寬 80。網頁終端機把這類符號的行排成兩格寬，見 web/app.js 的 artLine()，2026-12-09）。最底下是否還有一行，log 看不出來。')
    A('')
    A('### C. 舊資料（設計表原文）')
    A('')
    for c in order:
        r = rooms[c]
        if r['source'].startswith('舊資料') and not r.get('grass'):
            show(c)
    A('#### 草原（B32～J40 共 25 格共用）')
    A('')
    A('```')
    A('草原 - ')
    L.extend(wrap(join_lines(grass_text(rooms))))
    A('```')
    A('')
    A('## 七、已決定與待確認')
    A('')
    A('### 已決定（使用者，2026-12-08 以前）')
    A('')
    for t in DECIDED:
        A('- ' + t)
    A('')
    A('### 待確認')
    A('')
    for i, t in enumerate(QUESTIONS, 1):
        A('%d. %s' % (i, t))
    A('')
    return '\n'.join(L) + '\n'


def grass_text(rooms):
    return norm(join_lines(rooms['B32']['raw'].split('\n\n')[0]))


DECIDED = [
    '大黑熊、小黑熊不放（J48 綠沼先沒有 NPC）。',
    '劍客 x4（N34）使用水嵐縣的劍客，改成長劍＋短劍（都隨機擲詞綴）與布衣；水嵐縣那位同步修改（已改，兩區共用 /d/npc/swordman.c）。',
    '白齊（F24）、劉乙忘玄（N22）搬到新位置（2026-12-09）：從亂葬崗、太乙觀搬到 d/chin/npc/，原處不再有他們。',
    'J14 藏紅花 x2（Saffron，ID saffron／flower，可堆疊）：一朵價值 20 兩，吃下食物 +20、精氣神各回復 10～15。',
    'V14 太陽狼草：吃下食物 -200、飲水歸 0；P44 引水竹（Bamboo，容量 200 升，喝完自動補滿）。',
    '圖層：F24、H24、J24 同一層（二樓）；貨倉 R20 往下接雜物倉 F16（沿用舊 log）。',
    'northup／southup 的畫法（southup 畫左下）：同意，保留標記。',
    '後山 N56 往西南接太乙觀叉路口（`/d/taiyi/fork`）；草原等其他對外出口先不開。',
    '資料夾 `d/chin/`、檔名用格子代號小寫、`map/area` 為「青邪宮」；圖層：二樓＝F24／H24／J24，地下＝F12／F14／F16／H12／H14／後院 J14～X14／Z14／Z12，井底＝J12。',
    'F14 傳武廳的隱藏 north 出口要開：N30 roll 筆筒後，該玩家看得見、走得過（效果到離線為止，重複下指令不消失）。',
    '舊貨商 L44 是當鋪（HOCKSHOP、非戰區）；有效果的指令都要做：immerse 霧氣、touch 綠沼、whistle 老牛、roll 筆筒。',
    'N48、P46 照原文保留「三十年禁地約」的敘述；舊敘述統一成現在各房間的樣式（全形標點、改錯字）。',
]

QUESTIONS = [
    'F14 隱藏出口的目的地是八穴鬼徑第一關橫骨房（F12），八穴鬼徑依 `docs/maps/八穴鬼徑與NPC.xlsx` 製作（2026-12-10），見第五節。',
    '**暫定效果**：immerse 深綠色的霧氣只有設計表的慘叫敘述，我讓它扣一點氣血（5～14 點）；要改成別的效果（中毒、昏倒…）請說。',
    'touch 綠沼會爬出鬼臉蟾（`d/chin/npc/ghost_toad.c`），whistle 會叫出踏天神牛（`d/chin/npc/old_ox.c`），2026-12-10 做好。',
]


if __name__ == '__main__':
    data = main()
    rooms, ex, cmd, edges, special, grass_npc, probs, cells, grid = data
    print('房間', len(rooms), '連線', len(edges), '問題', probs)
    OUT_MD.write_text(write(*data), encoding='utf-8')
