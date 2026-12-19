# 恨無敵（Vicch）：扮成玩家、遊走、見人就打；死後三十分鐘輪流在兩處重生（使用者指定，2026-12-19）。
# 設計見 docs/NPC_VICCH.md。
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'


def test_vicch_looks_like_player_and_hunts():
    s = (MUD / 'd/snow/npc/vicch.c').read_text(encoding='utf-8')
    assert 'set_name("恨無敵", ({ "vicch" }));' in s and 'set("title", "冷梅莊弟子");' in s
    assert 'set_race("headless");' in s and 'set("long"' not in s
    assert 'set("attitude", "aggressive");' in s and 'int aggressive_attack(object ob)' in s
    for cmd in ('command("hmm");', 'command("smirk");', 'command("pk " +', 'command("kill " +'):
        assert cmd in s, cmd
    assert 'room->query("no_fight")' in s and 'INN->vicch_died()' in s
    assert (ROOT / 'docs/NPC_VICCH.md').exists()


def test_inn_respawns_one_vicch_after_half_an_hour():
    s = (MUD / 'd/snow/inn_hall.c').read_text(encoding='utf-8')
    assert '#define VICCH_RESPAWN  1800' in s and 'children(VICCH)' in s
    assert "/d/snow/square_w" in s and "/d/wutang/inn" in s
    assert 'replace_program' not in s   # 有自己的函式就不能 replace_program
