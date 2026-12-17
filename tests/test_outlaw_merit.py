# 土匪檔（/feature/npc/outlaw.c）：軍人殺死土匪得戰場功勳 = 等級 × 倍數（使用者指示，2026-12-17）。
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
RAIDERS = ['bandit_thug', 'fierce_bandit', 'rough_bandit', 'ou_yang_chien', 'gong_sun_gui',
           'si_ma_chiang', 'hsi_men_chih']


def read(p):
    return Path(p).read_text(encoding='utf-8')


def rate(lv):
    # 與 outlaw.c、soldier.c 相同的倍數表。
    if lv <= 25:
        return 1
    return min((lv - 26) // 5 + 2, 10)


def test_outlaw_formula():
    s = read(MUD / 'feature/npc/outlaw.c')
    assert 'killer->gain_score("military service", lv * rate);' in s
    assert 'if( lv <= 25 ) rate = 1;' in s and 'else rate = (lv - 26) / 5 + 2;' in s
    assert 'if( rate > 10 ) rate = 10;' in s
    assert 'userp(killer)' in s
    # 土匪檔只管戰場功勳，不能帶反應函式，否則會與 F_FIGHTER 衝突。
    assert 'accept_fight' not in s and 'accept_kill' not in s
    assert [rate(x) for x in (1, 25, 26, 30, 31, 61, 65, 66, 99)] == [1, 1, 2, 2, 3, 9, 9, 10, 10]
    # chard.c 仍會呼叫被殺人物的 killed_by()。
    assert 'victim->killed_by(killer, corpse);' in read(MUD / 'adm/daemons/chard.c')


def test_outlaws_inherit_and_no_manual_bounty():
    for f in OUTLAWS:
        s = read(MUD / (f + '.c'))
        assert 'inherit "/feature/npc/outlaw.c";' in s, f
        assert '"military service"' not in s, f
    for f in RAIDERS:
        s = read(MUD / 'd/lee/npc' / (f + '.c'))
        assert 'inherit "/d/lee/npc/raider";' in s, f
        assert '"military service"' not in s, f
