from pathlib import Path
import json

# 人力車：青邪廣場 ↔ 五堂鎮口（小鼠兒、老火，使用者指示 2026-12-12）。
ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'


def read(p):
    return (MUD / p).read_text(encoding='utf-8')


def test_rickshaw_rules():
    s = read('d/wutang/npc/rickshaw.c')
    assert 'string *STOPS  = ({ "/d/chin/t44", "/d/wutang/entrance" });' in s
    assert 'int    *FARES  = ({ 500, 1000 });' in s           # 青邪出發五兩、五堂鎮出發十兩碎銀
    assert 'ob->value() < FARES[i]' in s and 'ob->value() > FARES[i]' in s   # 不足、多給都不收
    assert '#define SWAP_TICKS    5' in s and '#define TRAVEL_TICKS  5' in s
    # 小鼠兒放青邪、老火放五堂鎮，一邊一隻（比照老駱、小黃，使用者指示 2026-12-18）。
    for npc, cart, partner in (('d/chin/npc/young_man', 'rickshaw_mouse', '/d/wutang/npc/old_fire'),
                               ('d/wutang/npc/old_fire', 'rickshaw_fire', '/d/chin/npc/young_man')):
        s = read('%s.c' % npc)
        assert 'inherit "/d/wutang/npc/rickshaw";' in s
        assert 'set("cart_room", "/d/wutang/%s");' % cart in s
        assert 'set("rickshaw_partner", "%s");' % partner in s
        assert 'start_rickshaw();' in s and '(: pitch :)' in s
        for key in ('short', 'over'):
            assert '$DEST' in s and '$PRICE' in s


def test_carts():
    for r in ('rickshaw_mouse', 'rickshaw_fire'):
        s = read('d/wutang/%s.c' % r)
        assert 'set("no_fight", 1);' in s and 'set("exits"' not in s, r


def test_web_map():
    g = json.loads((ROOT / 'web/world_static_map.json').read_text(encoding='utf-8'))
    layers = {n['id']: n.get('layer') for n in g['nodes'] if n['id'].startswith('/d/wutang/rickshaw_')}
    assert layers == {'/d/wutang/rickshaw_mouse': '小鼠兒的車', '/d/wutang/rickshaw_fire': '老火的車'}


if __name__ == '__main__':
    for name, fn in list(globals().items()):
        if name.startswith('test_') and callable(fn):
            fn()
    print('ok')
