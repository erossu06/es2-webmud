"""青邪衛士共用繼承檔與尋仇標記（使用者指示，2026-12-17）。"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
NPC = MUD / 'd' / 'chin' / 'npc'
GUARDS = ('blade_guard', 'black_guard', 'chin_guard', 'red_guard')


def read(p):
    return p.read_text(encoding='utf-8')


def test_base_sets_chin_mark():
    s = read(NPC / 'chin_base.c')
    assert 'inherit "/custom/legacy_npc/legacy_npc";' in s
    assert '#define CHIN_MARK "chin"' in s
    assert 'set("vendetta_mark", CHIN_MARK)' in s
    assert 'static int chin_mark_set = set_chin_mark();' in s


def test_four_guards_inherit_base():
    for n in GUARDS:
        s = read(NPC / f'{n}.c')
        assert 'inherit "/d/chin/npc/chin_base";' in s, n
        assert 'inherit "/custom/legacy_npc/legacy_npc";' not in s, n
        # 標記由基底設定，衛士不另外覆寫成別的記仇對象。
        assert 'vendetta_mark' not in s, n


def test_system_vendetta_hooks_still_present():
    assert 'killer->add("vendetta/" + victim->query("vendetta_mark"), 1);' in read(MUD / 'adm' / 'daemons' / 'chard.c')
    a = read(MUD / 'feature' / 'char' / 'attack.c')
    assert 'this_player()->query("vendetta/" + query("vendetta_mark"))' in a
