# 土匪檔（/feature/npc/bandit.c，F_BANDIT）：軍人殺死土匪得戰場功勳 = 等級 × 倍數（使用者指示，2026-12-17）。
# 設計見 docs/BANDIT_MERIT.md。
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'

OUTLAWS = [
    'd/blackwind/npc/bandit', 'd/blackwind/npc/bandit_guard', 'd/blackwind/npc/bandit_rough',
    'd/blackwind/npc/bandit_thief', 'd/blackwind/npc/hall_guard', 'd/blackwind/npc/chang_ba',
    'd/blackwind/npc/chi_pai', 'd/blackwind/npc/guan_pai', 'd/blackwind/npc/hsiao_chu_san',
    'd/blackwind/npc/lee_hon_yun', 'd/blackwind/npc/wang_pin', 'd/blackwind/npc/wife_hsiao',
    'd/blackwind/npc/yen_kuang_phon',
    'd/goat/npc/scout', 'd/goat/npc/bandit_thug', 'd/goat/npc/fierce_bandit', 'd/goat/npc/rough_bandit',
    'd/lee/npc/raider', 'd/lee/npc/bandit_scout',
    'd/oldpine/npc/bandit', 'd/oldpine/npc/bandit_minion', 'd/oldpine/npc/xue_biao',
    'd/swaylan/forest/npc/bandit', 'd/swaylan/forest/npc/bandit_leader', 'd/swaylan/forest/npc/bandit_chief',
    'd/swaylan/forest/npc/bandit_captain', 'd/swaylan/forest/npc/bandit_general',
]
# 不主動攻擊的土匪（使用者指示，2026-12-17）；李家村入侵者由 raid_act() 自己找人動手。
PEACEFUL = {'d/blackwind/npc/guan_pai', 'd/blackwind/npc/hsiao_chu_san', 'd/blackwind/npc/wife_hsiao',
            'd/blackwind/npc/wang_pin', 'd/goat/npc/scout', 'd/lee/npc/bandit_scout',
            'd/swaylan/forest/npc/bandit_captain', 'd/swaylan/forest/npc/bandit_general', 'd/lee/npc/raider'}
RAIDERS = ['bandit_thug', 'fierce_bandit', 'rough_bandit', 'ou_yang_chien', 'gong_sun_gui',
           'si_ma_chiang', 'hsi_men_chih']


def read(p):
    return Path(p).read_text(encoding='utf-8')


def rate(lv):
    # 與 bandit.c、soldier.c 相同的倍數表。
    if lv <= 25:
        return 1
    return min((lv - 26) // 5 + 2, 10)


def test_outlaw_formula():
    s = read(MUD / 'feature/npc/bandit.c')
    assert 'killer->gain_score("military service", lv * rate);' in s
    assert 'if( lv <= 25 ) rate = 1;' in s and 'else rate = (lv - 26) / 5 + 2;' in s
    assert 'if( rate > 10 ) rate = 10;' in s
    assert 'userp(killer)' in s
    # 預設主動攻擊。
    assert 'this_object()->set("attitude", "aggressive");' in s
    assert 'static int bandit_attitude_set = set_bandit_attitude();' in s
    # 土匪檔不能帶反應函式，否則會與 F_FIGHTER 衝突。
    assert 'accept_fight' not in s and 'accept_kill' not in s
    assert [rate(x) for x in (1, 25, 26, 30, 31, 61, 65, 66, 99)] == [1, 1, 2, 2, 3, 9, 9, 10, 10]
    # chard.c 仍會呼叫被殺人物的 killed_by()。
    assert 'victim->killed_by(killer, corpse);' in read(MUD / 'adm/daemons/chard.c')


def test_outlaws_inherit_and_no_manual_bounty():
    for f in OUTLAWS:
        s = read(MUD / (f + '.c'))
        assert 'inherit F_BANDIT;' in s or 'inherit "/feature/npc/bandit.c";' in s, f
        assert ('set("attitude", "peaceful");' in s) == (f in PEACEFUL), f
        assert 'set("attitude", "aggressive");' not in s, f
        assert '"military service"' not in s, f
    for f in RAIDERS:
        s = read(MUD / 'd/lee/npc' / (f + '.c'))
        assert 'inherit "/d/lee/npc/raider";' in s, f
        assert '"military service"' not in s, f


def test_rogue_renamed():
    # 原本的 F_BANDIT（市井無賴型反應）改名 F_ROGUE。
    h = read(MUD / 'include/npc.h')
    assert '#define F_BANDIT\t\t"/feature/npc/bandit.c"' in h and '"/feature/npc/rogue.c"' in h
    assert 'accept_fight' in read(MUD / 'feature/npc/rogue.c')
    for f in ('d/snow/npc/oldman.c', 'd/qiaoyin/npc/vagabond.c'):
        assert 'inherit F_ROGUE;' in read(MUD / f), f
        # 市井無賴、黑衣老人也是土匪，但不主動攻擊（使用者指示，2026-12-17）。
        s = read(MUD / f)
        assert 'inherit F_BANDIT;' in s and 'set("attitude", "peaceful");' in s, f
    assert not (MUD / 'feature/npc/outlaw.c').exists()


def test_huang_spares_thieves():
    s = read(MUD / 'd/goat/npc/huang.c')
    assert 'command("backstab " + ob->query("id"));' in s   # 先試偷襲（2026-12-17）
    assert 'ob->query_class() != "thief"' in s and 'query("custom_faction") != "thief.yin"' not in s


def test_lee_raid_starter_merit():
    # 李家村事件結束時，開啟者是軍人額外得到 1500 戰場功勳，不是軍人得 1500 聲望（使用者指示，2026-12-17）。
    s = read(MUD / 'daemon/misc/lee_raid_d.c')
    assert '#define STARTER_MERIT 1500' in s
    fin = s.split('void finish()\n', 1)[1].split('\n}', 1)[0]
    assert 'reward_who = cur_who;' in fin and fin.index('reward_who = cur_who;') < fin.index('cur_who = "";')
    assert 'reward_starter();' in s.split('void finish_3()', 1)[1].split('\n}', 1)[0]
    r = s.split('void reward_starter()\n', 1)[1].split('\n}', 1)[0]
    assert 'find_player(reward_who)' in r and 'gain_score("military service", STARTER_MERIT)' in r
    # 不是軍人改得聲望。
    assert '#define STARTER_FAME  1500' in s
    assert 'query_class() == "soldier"' in r and 'gain_score("reputation", STARTER_FAME)' in r


def test_bandit_backstab_first():
    # 主動攻擊時符合偷襲條件就先偷襲，不符合才直接下殺手（使用者指示，2026-12-17）。
    c = read(MUD / 'adm/daemons/combatd.c')
    body = c.split('start_aggressive (object me, object obj)', 1)[1].split('\n}', 1)[0]
    hook = 'if( function_exists("aggressive_attack", me) && me->aggressive_attack(obj) ) return;'
    assert hook in body and body.index(hook) < body.index('message_vision') < body.index('me->kill_ob(obj);')
    s = read(MUD / 'feature/npc/bandit.c')
    f = s.split('aggressive_attack(object ob)\n', 1)[1].split('\n}', 1)[0]
    # 不必練過偷襲暗算（使用者指示，2026-12-17）。
    assert 'query_skill' not in f and 'command("backstab " + ob->query("id"));' in f
    assert 'return this_object()->is_busy() || is_fighting(ob);' in f
