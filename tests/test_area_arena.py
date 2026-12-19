"""武威營擂台（d/arena，docs/AREA_ARENA.md；使用者指示，2026-12-19）。"""
from pathlib import Path
import json
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
A = MUD / 'd' / 'arena'
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east',
       'southup': 'northdown', 'northdown': 'southup'}
NOSTART = set('﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…')
RINGS = [f'ring{r}{c}' for r in range(1, 5) for c in range(1, 5)]


def read(p):
    return p.read_text(encoding='utf-8')


def exits(path):
    m = re.search(r'set\("exits", \(\[(.*?)\]\)\);', read(path), re.S)
    out = {}
    for d, rel, ab in re.findall(r'"([a-z]+)" : (?:__DIR__"([^"]+)"|"(/[^"]+)")', m.group(1) if m else ''):
        out[d] = rel or ab
    return out


def long_of(path):
    return re.search(r'@LONG\n(.*?)\nLONG', read(path), re.S).group(1)


def wrap(s, width=70, first=4):
    out, L = '', first
    for ch in s:
        cw = 2 if ord(ch) > 127 else 1
        if (cw > 1 or ch == ' ') and L + cw > width and ch not in NOSTART:
            out += '\n'
            L = 0
        if ch == ' ' and L == 0:
            continue
        out += ch
        L += cw
    return out.split('\n')


def test_rooms():
    rooms = sorted(p.stem for p in A.glob('*.c'))
    assert rooms == sorted(['path', 'slope', 'stand'] + RINGS)
    assert sorted(p.stem for p in (A / 'npc').glob('*.c')) == ['chang', 'si_ma']
    for r in rooms:
        area = '喬陰東郊' if r in ('path', 'slope') else '武威擂台'
        assert f'set("map/area", "{area}");' in read(A / (r + '.c')), r


def test_route_from_fork():
    assert exits(MUD / 'd/qiaoyin_east/fork.c')['east'] == '/d/arena/path'
    assert exits(A / 'path.c') == {'west': '/d/qiaoyin_east/fork', 'east': 'slope'}
    assert exits(A / 'slope.c') == {'west': 'path', 'southup': 'stand'}
    assert exits(A / 'stand.c') == {'northdown': 'slope'}


def test_ring_is_closed_4x4():
    # 擂台沒有出口，打出勝負才離開（使用者指示，2026-12-19）
    for name in RINGS:
        r, c = int(name[4]), int(name[5])
        ex = exits(A / (name + '.c'))
        want = {}
        if r > 1: want['north'] = f'ring{r-1}{c}'
        if r < 4: want['south'] = f'ring{r+1}{c}'
        if c < 4: want['east'] = f'ring{r}{c+1}'
        if c > 1: want['west'] = f'ring{r}{c-1}'
        assert ex == want, name
        for d, t in ex.items():
            assert exits(A / (t + '.c'))[OPP[d]] == name
        s = read(A / (name + '.c'))
        assert '#include "ring.h"' in s and 'no_fight' not in s
    for name in ('ring11', 'ring14', 'ring41', 'ring44'):
        assert read(A / (name + '.c')).count('角")') == 1
    assert 'set("short", "擂台東北角");' in read(A / 'ring14.c')


def test_layout_rules():
    for p in A.glob('*.c'):
        t = long_of(p)
        lines = wrap(t)
        if p.stem != 'stand':      # 小看台是舊站敘述
            assert 3 <= len(lines) <= 4, p.stem
            assert len(lines[-1].strip()) >= 6, p.stem
        assert max(sum(2 if ord(c) > 127 else 1 for c in l) for l in lines) + 4 <= 74, p.stem
        for l in lines[1:]:
            assert l[0] not in NOSTART, (p.stem, l)
        assert not re.search(r'[（(][a-z ]+[）)]', t), p.stem
        assert not re.search(r'\d+ ?級|等級', t), p.stem


def test_stand_legacy_text():
    t = long_of(A / 'stand.c')
    assert t.startswith('這兒是擂台前的看台, 前邊的木牆上貼著比武大會的規定')
    assert '維持擂台的秩序' in t and '制序' not in t
    assert t.endswith('看台兩側的木板上貼滿了琳琅滿目的各式榜單，紅紙黑字，密密麻麻寫著歷來擂台好手的名號與戰績。')
    s = read(A / 'stand.c')
    assert 'npc/chang" : 1' in s and 'npc/si_ma" : 1' in s


def test_npc_ids():
    assert 'set_name("張副將", ({ "chang arbitrator", "chang", "arbitrator" }));' in read(A / 'npc/chang.c')
    assert 'set_name("司馬牙將", ({ "si-ma assistant", "si-ma", "assistant" }));' in read(A / 'npc/si_ma.c')


def test_arena_rules():
    s = read(MUD / 'daemon/misc/arena_d.c')
    for want in ['#define FEE         50000', '#define WAIT_TICKS  60', '#define END_TICKS   3',
                 '#define COOL_TICKS  3', '#define RANK_MIN    10',
                 'string query_save_file() { return DATA_DIR + "daemon/arena"; }',
                 'message("channel:event"', '雕像被從武威營擂台上扛了下來', 'KO_MSG', '打飛出場', '力壓群雄',
                 'ob->set_stat_current(st, max / 10);', 'ob->set_temp("last_location", STAND);']:
        assert want in s, want
    # 打飛一人：對手勝場 +1、場次 +1；被打飛只記場次
    assert 'add_record(ob, 0);' in s and 'add_record(killer, 1);' in s
    c = read(A / 'npc/chang.c')
    assert 'ob->value() != ARENA_D->query_fee()' in c and '人在比武中，請稍候。' in c


def test_no_death_hook():
    s = read(MUD / 'std/race/humanoid.c')
    body = s[s.index('if( flag["HP"] )'):s.index('ob->die();')]
    assert 'function_exists("arena_defeat", environment(ob))' in body
    assert 'environment(ob)->arena_defeat(ob, killer)' in body
    h = read(A / 'ring.h')
    assert 'int arena_defeat(object ob, object killer)' in h and 'add_action("do_quit", "quit");' in h


def test_web_map():
    g = json.loads(read(ROOT / 'web/world_static_map.json'))
    ids = {n['id'] for n in g['nodes'] if n['id'].startswith('/d/arena/')}
    assert len(ids) == 19
    assert any(e['from'] == '/d/qiaoyin_east/fork' and e['to'] == '/d/arena/path' for e in g['edges'])


def test_boards():
    # 榜單（使用者指示，2026-12-19）
    s = read(MUD / 'daemon/misc/arena_d.c')
    for name in ['演武榜', '武者榜', '道士榜', '盜賊榜', '書生榜', '方士榜', '軍人榜', '和尚榜', '平民榜',
                 '冷梅榜', '虎刀榜', '封山榜', '哭笑榜', '雪吟榜', '古劍榜', '玄天榜', '步玄榜', '瑯夷榜',
                 '隱教榜', '朱衣榜', '素衣榜', '玄衣榜', '紫衣榜', '幻霧榜', '隱風榜', '靈雲榜', '武陀榜',
                 '龍圖榜', '振武榜', '武威榜', '人類榜', '阿修羅榜', '夜叉榜', '巫首榜', '刑天榜',
                 '雨師妾榜', '無腸榜', '釘靈榜', '焦僥榜', '厭火榜', '黑齒榜', '人類族榜']:
        assert f'"{name}"' in s, name
    assert '#define MATCH_SHOW  3' in s and 'add_versus(killer, ob);' in s
    assert '(look 演武榜)' in s
    st = read(A / 'stand.c')
    assert 'ARENA_D->board_text(arg)' in st and 'replace_program' not in st


def test_board_layout():
    # 排行一行：名次、名字(Id)、勝率，不畫長條；前三名比照精氣神 HIY、HIR、HIB（使用者指示，2026-12-19）
    s = read(MUD / 'daemon/misc/arena_d.c')
    assert 'rate_bar' not in s and '■' not in s
    assert 'sprintf(" %2d  %s %6s", i + 1,' in s
    assert 'string *colors = ({ HIY, HIR, HIB });' in s
    # 門派對戰：不寫「對」、阿拉伯數字、門派名後接全形空白（網頁版不會誤認成房名）
    assert '"    %s　%s  %6s\\n"' in s and '"共 " + v[1] + " 場、勝 " + v[2] + " 場"' in s


def test_wait_on_stand():
    # 繳錢在小看台候場，開打才傳上擂台；擂台從不設非戰區（使用者指示，2026-12-19）
    d = read(MUD / 'daemon/misc/arena_d.c')
    assert 'no_fight' not in d and 'no_fight' not in read(A / 'ring.h')
    assert 'foreach(object f in fighters) {' in d and 'send_to_ring(f, RING_DIR + cells[k]);' in d
    assert 'void rescue_ring()' in d and 'catch(tick_work())' in d
    assert 'find_call_out("tick") < 0' in d and 'ARENA_D->query_state();' in read(A / 'ring.h')
