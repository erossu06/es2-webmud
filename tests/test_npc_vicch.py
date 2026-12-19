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
    # 額外攻勢、守勢；一次丹藥；第二次傷重未昏倒就消失 10 tick，回來精氣神三分之二。
    assert 'add_temp("apply/intimidate", 200);' in s and 'add_temp("apply/wittiness", 100);' in s
    assert 'set_recovery(1);' in s and '#define AWAY_TIME  (10 * TICK)' in s
    assert 'query_stat_maximum(st) * 2 / 3' in s and '瞬間由這個世界消失' in s and '重新連線回到這個世界' in s
    assert 'set("buddha_zarn/leaf_chance", 33);' in s and 'set("buddha_zarn/smash_chance", 33);' in s
    z = (MUD / 'daemon/skill/buddha_zarn.c').read_text(encoding='utf-8')
    assert 'me->query("buddha_zarn/leaf_chance")' in z and 'if( smash && !leaf )' in z
    for money in ('"/obj/money/gold", 40 + random(61)', '"/obj/money/silver", 1000 + random(1001)',
                  '"/obj/money/coin", 500 + random(4501)'):
        assert money in s, money


def test_inn_respawns_one_vicch_after_half_an_hour():
    s = (MUD / 'd/snow/inn_hall.c').read_text(encoding='utf-8')
    assert '#define VICCH_RESPAWN  1800' in s and 'children(VICCH)' in s
    assert "/d/snow/square_w" in s and "/d/wutang/inn" in s
    assert 'replace_program' not in s   # 有自己的函式就不能 replace_program


def test_pker_switch():
    cmd = (MUD / 'cmds/wiz/pker.c').read_text(encoding='utf-8')
    d = (MUD / 'daemon/misc/pker_d.c').read_text(encoding='utf-8')
    inn = (MUD / 'd/snow/inn_hall.c').read_text(encoding='utf-8')
    assert 'PKER_D->set_enabled(id, flag == "on")' in cmd and 'int help(object me)' in cmd
    assert '"vicch": ([' in d and 'DATA_DIR + "daemon/pker"' in d and '瞬間由這個世界消失' in d
    assert '"/daemon/misc/pker_d"->query_enabled("vicch")' in inn and '連線進入這個世界' in inn
