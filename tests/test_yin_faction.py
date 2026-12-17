import re
from pathlib import Path

# 隱教：小孚遊功、鷹爪功、移形換影、戰中快速背刺、師父利丰華、野羊山
# （使用者定案，2026-12-16；docs/martial_arts/隱教_門派設計.md、docs/AREA_GOAT.md）。
ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'


def read(p):
    return re.sub(r'\x1b\[[0-9;]*m', '', (MUD / p).read_text(encoding='utf-8'))


def test_eagle_claw_moves_no_eagle_char():
    s = read('daemon/skill/eagle_claw.c')
    names = re.findall(r'"name": "([^"]+)"', s)
    assert names == ['盤空尋蹤', '斂翅俯擊', '振羽裂雲', '迴風攫兔', '孤啄千仞', '搏天掏心']
    actions = re.findall(r'"action": "([^"]+)"', s)
    assert len(actions) == 6 and not any('鷹' in a for a in actions)
    assert 'art_entry     = 20;' in s and '#define SOAR_LEVEL  120' in s and '#define SOAR_COST   80' in s
    assert '"armor":    sk / 2,' in s and '"awarness": sk * 2,' in s and '"move":     sk,' in s
    assert 'call_out("remove_soar", (sk / 2) * 2, me, bonus);' in s


def test_quick_backstab_rules():
    s = read('daemon/skill/eagle_claw.c')
    body = s[s.index('int combat_backstab('):]
    assert 'me->skill_mapped("force") == "shadow shift"' in s and 'me->skill_mapped("dodge") == "shadow shift"' in s
    assert '#define QB_FATIGUE  3' in s and '#define QB_MAX_FAT  50' in s and '#define QB_BUSY     2' in s
    assert 'atk = bonus * 3 / 4;' in body and 'dmg = bonus * 3 / 8;' in body
    # 不給經驗、不算重大惡行、失敗對手不反擊
    assert 'improve_skill' not in body and 'mortal sin' not in body and 'victim->attack' not in body
    b = read('cmds/std/backstab.c')
    assert 'if( me->is_fighting() && me->skill_mapped("unarmed") != "eagle claw"\n    &&  !can_quick_backstab(me) )' in b
    assert 'function_exists("combat_backstab", art)' in b


def test_shadow_shift():
    s = read('daemon/skill/shadow_shift.c')
    assert 'return usage == "force" || usage == "dodge";' in s
    assert '#define ENTRY     10' in s and '#define FADE_COST 100' in s and '#define FADE_TICK 60' in s
    assert 'me->query_level() < 10' in s and 'query_personal_skill_cap("lightswift")' in s
    assert 'improve_skill' not in s   # 只能靠閃躲修練


def test_lightswift():
    s = read('daemon/skill/lightswift.c')
    assert '#define ENTRY   15' in s and 'me->advance_stat("gin", 2);' in s and 'me->advance_stat("sen", 1);' in s
    assert 'perform_action' not in s
    # 只能靠閃躲累積經驗：沒有 exert lightswift，也不給基本內功點數（使用者定案，2026-12-16）。
    assert 'me->query_level() < 5' in s
    assert 'do_exercise' not in s and 'improve_restored_force_tick' not in s


def test_master_li_fong_hwa():
    s = read('d/goat/npc/li_fong_hwa.c')
    assert 'ob->query("thief_token")' in s
    assert '笑吟吟地望著' in s and 'set("title", "隱教弟子")' in s
    assert '({ "lightswift", "eagle claw", "shadow shift", "force" })' in s
    assert 'skill == "force" && me->query_level() < 5' in s
    assert 'exert_function("fade shadow")' in s and 'perform_action("eagle claw", "soar")' in s
    assert 'backstab' not in s


def test_help_files():
    for f in ('thief.yin', 'lightswift', 'eagle_claw', 'shadow_shift'):
        assert (MUD / 'docs' / 'help' / (f + '.txt')).exists()
    assert 'thief.yin        隱教' in read('docs/help/classes.txt')


def test_goat_gate_and_links():
    g = read('d/goat/gate.c')
    assert '想進寨就把憑證亮 (show) 出來' in g and '/d/npc/obj/horn_blade' in g and 'goat_tally' in g
    assert '#define ARROW_DMG   50' in g and 'me->query_stat_maximum("kee") / 2' in g
    assert '"north" : "/d/goat/sroad1"' in read('d/snow/ngate.c')
    assert '(enter)' in read('d/goat/hut2.c')
    smith = read('d/goat/npc/smith_chin.c')
    assert '老夫避世到這山上﹐只求一口安穩飯﹐你非要這樣逼我﹖' in smith and 'set_recovery(1);' in smith


def test_combat_backstab_needs_concentrate():
    s = read('daemon/skill/eagle_claw.c')
    body = s[s.index('int combat_backstab(object me, object victim)'):]
    assert 'mapp(me->query_condition("concentrate"))' in body
    assert '你心神未凝﹐看不準閃身偷襲的時機。' in body
