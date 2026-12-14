"""黑風山寨（d/blackwind/）：照舊站紀錄製作，2026-12-13 由喬陰東郊的林間道接進來。

設計與使用者決定見 docs/AREA_BLACKWIND.md。
"""
from pathlib import Path
import json
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
B = MUD / 'd' / 'blackwind'
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east', 'northeast': 'southwest',
       'southwest': 'northeast', 'northwest': 'southeast', 'southeast': 'northwest', 'enter': 'out', 'out': 'enter',
       'eastdown': 'westup', 'westup': 'eastdown', 'northup': 'southdown', 'southdown': 'northup',
       'eastup': 'westdown', 'westdown': 'eastup', 'up': 'down', 'down': 'up'}
NOSTART = set('﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…')
# 用指令進出、或一邊是機關的出口（另有專門的檢查）
ONE_WAY = {('great_hall', 'out'), ('east_chamber', 'west'), ('west_chamber', 'east'), ('valley', 'down'),
           ('side_yard', 'southwest'), ('foothill', 'enter'), ('weed_pile', 'east')}
NEW = {'tea_shed', 'forest_e1', 'forest_e2', 'forest_e3', 'rock_pile', 'side_yard', 'stone_steps', 'tunnel',
       'maze_s', 'mist_wood1', 'mist_wood2', 'swamp_n', 'forest_w0'}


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


def width(s):
    return sum(2 if ord(c) > 127 else 1 for c in s)


def wrap(s, w=70, first=4):
    out, L = '', first
    for ch in s:
        cw = 2 if ord(ch) > 127 else 1
        if L + cw > w and ch not in NOSTART:
            out += '\n'
            L = 0
        out += ch
        L += cw
    return out.split('\n')


def rooms():
    return sorted(B.glob('*.c'))


def test_rooms_npcs_objects():
    assert len(rooms()) == 54
    for p in rooms():
        s = read(p)
        assert re.search(r'set\("map/area", "(黑森林|黑風山|黑風寨)"\);', s), p.stem
        for f in re.findall(r'__DIR__"((?:npc|obj)/[a-z_]+)"', s):
            assert (B / (f + '.c')).exists(), (p.stem, f)
        for f in re.findall(r'"(/(?:custom|d|obj)/[a-z_/]+)"', s):
            assert (MUD / (f.lstrip('/') + '.c')).exists(), (p.stem, f)
    for p in list((B / 'npc').glob('*.c')) + list((B / 'npc/obj').glob('*.c')) + list((B / 'obj').glob('*.c')):
        for f in re.findall(r'"(/(?:custom|d|obj)/[a-z_/]+)"', read(p)):
            assert (MUD / (f.lstrip('/') + '.c')).exists(), (p, f)
    for f in ['tunnel', 'passage', 'dungeon']:
        assert 'set("map/layer", "地下");' in read(B / (f + '.c'))


def test_exits_two_way():
    for p in rooms():
        for d, t in exits(p).items():
            if (p.stem, d) in ONE_WAY:
                continue
            if t.startswith('/'):
                back = exits(MUD / (t.lstrip('/') + '.c')).get(OPP[d])
                assert back == '/d/blackwind/' + p.stem, (p.stem, d, t)
            else:
                assert exits(B / (t + '.c')).get(OPP[d]) == p.stem, (p.stem, d, t)


def test_link_and_new_route():
    # 林間道 northeast → 小徑 → 森林中 → e、n、n、nw → 亂石堆，climb 石堆 → 山谷中，山谷中 down 回亂石堆（2026-12-13）
    assert exits(B / 'trail.c')['southwest'] == '/d/qiaoyin_east/fork'
    assert exits(B / 'forest_w2.c')['east'] == 'forest_e1'
    assert exits(B / 'forest_e1.c')['north'] == 'forest_e2'
    assert exits(B / 'forest_e2.c')['north'] == 'forest_e3'
    assert exits(B / 'forest_e3.c')['northwest'] == 'rock_pile'
    r = read(B / 'rock_pile.c')
    assert 'add_action("do_climb", "climb")' in r and '(climb)' in r and '石堆' in long_of(B / 'rock_pile.c') or '亂石' in long_of(B / 'rock_pile.c')
    assert exits(B / 'valley.c') == {'down': 'rock_pile'}
    v = read(B / 'valley.c')
    assert 'npc/chang_ba" : 1' in v and 'npc/bandit" : 2' in v   # 張霸的手下也是黑風寨土匪（2026-12-13）
    assert not (B / 'npc/hill_bandit.c').exists()


def test_chang_ba():
    s = read(B / 'npc/chang_ba.c')
    for x in ['set_level(67);', 'set_power("S");', 'set_skill("tiger-blade", 200);', 'set_skill("tiger force", 200);',
              'set_attr("cor", 45);', 'set_attr("str", 40);', 'set_attr("con", 60);',
              'set_stat_maximum("gin", 1500);', 'set_stat_maximum("kee", 2000);', 'set_recovery(3);',
              'exert_function("powerup")', '/custom/weapon/blade/tiger_blade', '/custom/weapon/blade/reckless_blade',
              'CYN "$N說道﹕想我張霸縱橫一世', '往自己脖子上一抹', '/d/blackwind/npc/obj/chang_ba_head']:
        assert x in s, x
    h = read(B / 'npc/obj/chang_ba_head.c')
    assert 'HIR "張霸的人頭" NOR' in h and '"head of chang ba"' in h


def test_puzzle_pieces():
    assert 'base_name(ob) != "/d/npc/obj/dragon_pill"' in read(B / 'npc/injured_man.c')
    assert '/d/blackwind/npc/obj/iron_key' in read(B / 'npc/injured_man.c')
    assert '"blackwind_dungeon"' in read(B / 'npc/obj/iron_key.c')
    assert '"blackwind_dungeon"' in read(B / 'passage.c') and '"blackwind_dungeon"' in read(B / 'dungeon.c')
    assert '/d/blackwind/npc/obj/stone_key' in read(B / 'npc/lee_hon_yun.c')
    assert '"blackwind_stone_door"' in read(B / 'npc/obj/stone_key.c')
    assert '"blackwind_stone_door"' in read(B / 'courtyard.c') and '"blackwind_stone_door"' in read(B / 'stone_steps.c')
    assert '__DIR__"npc/lee_hon_yun"' in read(B / 'east_chamber.c')
    assert '__DIR__"obj/gold_box"' in read(B / 'west_chamber.c') and '(roll)' in read(B / 'west_chamber.c')
    assert '/d/blackwind/obj/gold_seal' in read(B / 'obj/gold_box.c')
    assert 'base_name(ob) != "/d/blackwind/obj/gold_seal"' in read(B / 'npc/sen_chun.c')
    assert 'room->set("exits/northeast", __DIR__"side_yard")' in read(B / 'wind_road2.c')
    assert 'delete("exits/northeast")' in read(B / 'banyan2.c')
    assert 'create_door("enter", "寨門", "out", 0)' in read(B / 'summit_path.c')
    assert 'create_door("out", "寨門", "enter", 0)' in read(B / 'wind_road1.c')
    assert 'env->close_door("out")' in read(B / 'npc/chi_pai.c')


def test_text_layout():
    for p in rooms():
        t = long_of(p)
        lines = wrap(t)
        assert width(lines[0]) + 4 <= 70 and all(width(l) <= 70 for l in lines[1:]), p.stem
        for l in lines[1:]:
            assert l[0] not in NOSTART, (p.stem, l)
        assert not re.search(r'[（(][^（）()\n]{1,14}[）)]|[a-z]{3,}', t), p.stem
        if p.stem in NEW:
            assert 3 <= len(lines) <= 4 and width(lines[-1]) >= 12, (p.stem, lines)
    assert '天氣炎熱' in long_of(B / 'country_road.c')   # 使用者決定舊文不改（2026-12-13）
    for typo in ['適為了', '是乎', '使的', '堆在著裡', '燒的不成樣']:
        assert not any(typo in long_of(p) for p in rooms()), typo


def test_web_map():
    g = json.loads(read(ROOT / 'web/world_static_map.json'))
    ids = [n for n in g['nodes'] if n['id'].startswith('/d/blackwind/')]
    assert len(ids) == 54
    pos = [(n['x'], n['y'], n.get('layer')) for n in ids]
    assert len(pos) == len(set(pos))
    assert any(e['from'] == '/d/qiaoyin_east/fork' and e['to'] == '/d/blackwind/trail' for e in g['edges'])
    labels = {n['id']: n['label'] for n in g['nodes']}
    assert labels['/d/qiaoyin_east/outside'] == '奉茶亭' and labels['/d/qiaoyin_east/fork'] == '林間道'
    # 同區相連的房間要落在九宮格內、方向一致（使用者 2026-12-14：小地圖不要跳來跳去）。
    # 只有沼澤和南邊森林中這條路拉長：黑森林東側那條往亂石堆的路跟湖畔一帶在舊站本來就疊在一起，
    # 拉長這一條，其他房間都能排進九宮格。
    vec = {'north': (0, -1), 'south': (0, 1), 'east': (1, 0), 'west': (-1, 0),
           'northeast': (1, -1), 'northwest': (-1, -1), 'southeast': (1, 1), 'southwest': (-1, 1)}
    node = {n['id']: n for n in ids}
    stretched = {('swamp', 'forest_w1'), ('forest_w1', 'swamp')}
    for e in g['edges']:
        a, b = node.get(e['from']), node.get(e['to'])
        if not a or not b or a.get('area') != b.get('area') or a.get('layer') != b.get('layer'):
            continue
        d = e['direction']
        base = d[:-2] if d.endswith('up') else d[:-4] if d.endswith('down') else d
        if base not in vec:
            continue
        dx, dy = b['x'] - a['x'], b['y'] - a['y']
        key = (a['id'].split('/')[-1], b['id'].split('/')[-1])
        if key in stretched:
            assert dx == 0 and dy * vec[base][1] > 0, key
        else:
            assert (dx, dy) == vec[base], (key, d, (dx, dy))


def test_weed_pile_and_ghost_forests():
    # 雜草堆在山腳下，pass 雜草進去；雜草堆 east 回山腳下（2026-12-13）
    f = read(B / 'foothill.c')
    assert 'add_action("do_pass", "pass")' in f and '(pass)' in f and '__DIR__"weed_pile"' in f
    assert exits(B / 'weed_pile.c') == {'east': 'foothill'}
    assert 'west' not in exits(B / 'country_road.c')
    # 預覽裡的虛線森林格都做成房間；兩間各放四隻動物
    for a, d, b in [('maze1', 'west', 'maze_w'), ('maze2', 'south', 'maze_s'), ('lake_forest2', 'north', 'maze_s'),
                    ('maze3', 'east', 'maze_e'), ('maze4', 'southeast', 'maze_e'), ('maze3', 'south', 'maze_s2'),
                    ('forest_path', 'east', 'mist_wood1'), ('forest', 'east', 'mist_wood2'),
                    ('swamp', 'north', 'swamp_n'), ('forest_w1', 'west', 'forest_w0')]:
        assert exits(B / (a + '.c'))[d] == b, (a, d)
    assert 'npc/wild_boar" : 4' in read(B / 'mist_wood1.c') and 'npc/macaque" : 4' in read(B / 'swamp_n.c')


def test_thunder_hammer():
    s = read(MUD / 'daemon/skill/thunder_hammer.c')
    assert s.count('"name":') == 6
    assert 'ma_coef  = 0;' in s and 'mm_start = 1;' in s and 'mm_minus = 0;' in s and 'mm_coef  = 10;' in s
    assert 'art_bonus = 0;' in s and 'perform' not in s and 'apply/' not in s
    assert '"thunder hammer":"天雷鎚法"' in read(MUD / 'data/chinese.o')
    assert (MUD / 'docs/help/thunder_hammer.txt').exists()
    assert (ROOT / 'docs/martial_arts/共通_天雷鎚法.md').exists()
    n = read(B / 'npc/sen_chun.c')
    assert 'improve_skill_exact("thunder hammer"' in n
