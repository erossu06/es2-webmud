"""周邊地圖：同一區域、同一分層的房間不可擠在同一格；上下（up/down）相連的房間要分層。"""
import json
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MAP = json.loads((ROOT / 'web/world_static_map.json').read_text(encoding='utf-8'))
NODES = {n['id']: n for n in MAP['nodes']}
# 迷宮刻意讓所有房間疊在同一格，讓玩家看不出自己走到哪裡。
MAZE_CELLS = {
    ('迷霧森林', '蘆葦叢', 9, 13),
    ('青邪宮', '地下', 422, 0),
}


def layer(n):
    return n.get('layer') or '地面'


def test_no_two_rooms_share_a_cell():
    cells = defaultdict(list)
    for n in MAP['nodes']:
        cells[(n.get('area'), layer(n), n['x'], n['y'])].append(n['id'])
    clash = {k: v for k, v in cells.items() if len(v) > 1 and k not in MAZE_CELLS}
    assert not clash, clash


def test_up_down_exits_change_layer():
    for e in MAP['edges']:
        if e['direction'] not in ('up', 'down'):
            continue
        a, b = NODES.get(e['from']), NODES.get(e['to'])
        if not a or not b or a.get('area') != b.get('area'):
            continue
        assert layer(a) != layer(b), (e['from'], e['to'])


def test_snow_tree_sits_above_square():
    tree, square = NODES['/d/snow/tree'], NODES['/d/snow/square']
    assert tree['layer'] == '樹上' and (tree['x'], tree['y']) == (square['x'], square['y'])
    assert 'set("map/layer", "樹上");' in (ROOT / 'source/upstream/mudlib/d/snow/tree.c').read_text(encoding='utf-8')
    ledge, deep = NODES['/d/oldpine/ledge'], NODES['/d/oldpine/cave_deep']
    assert ledge['layer'] == '平台' and (ledge['x'], ledge['y']) == (deep['x'], deep['y'])
    assert 'set("map/layer", "平台");' in (ROOT / 'source/upstream/mudlib/d/oldpine/ledge.c').read_text(encoding='utf-8')
