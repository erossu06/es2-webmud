import re
from pathlib import Path

# 女兒村匕法【正吞】【反咬】與語小梅解謎（使用者定案，2026-12-17；docs/martial_arts/盜賊_女兒村匕法.md）。
ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'


def read(p):
    return re.sub(r'\x1b\[[0-9;]*m', '', (MUD / p).read_text(encoding='utf-8'))



def test_four_moves_all_usable_and_named():
    for f, names in [
        ('daemon/skill/rightdagger.c', ['掠鬢遞鋒', '旋裙進步', '折腰探刃', '拂袖吞鋒']),
        ('daemon/skill/leftdagger.c', ['側身回刃', '轉袂反挑', '垂腕斜咬', '凌空倒刺']),
    ]:
        s = read(f)
        assert re.findall(r'"name": "([^"]+)"', s) == names
        assert '"lvl"' not in s and 'art_entry ' not in s   # 一學就全會
        for n in names:
            assert '「%s」' % n in s   # 招名顯示在敘述裡
        bonus = [int(x) for x in re.findall(r'"bonus": (\d+)', s)]
        assert 'art_bonus = 25;' in s and max(bonus) + 25 == 30
        assert 'query("gender") != "female"' in s and 'query_class() != "thief"' in s


def test_entry_messages():
    assert 'art_entry_msg = "你終於練成了「女兒村匕法【正吞】」。\\n";' in read('daemon/skill/rightdagger.c')
    assert 'art_entry_msg = "你終於練成了「女兒村匕法【反咬】」。\\n";' in read('daemon/skill/leftdagger.c')


def test_hold_and_parry():
    s = read('daemon/skill/rightdagger.c')
    assert '#define HOLD_BASE   34' in s and '#define HOLD_MAX    40' in s
    assert 'c = HOLD_BASE * me->query_skill(art_id, 1) * my_move / (200 * op_move);' in s
    assert 'opponent->start_busy(1);' in s
    # 技能 200、行動力 166 對梅影風（行動力 167）約 33%
    assert 34 * 200 * 166 // (200 * 167) == 33
    s = read('daemon/skill/leftdagger.c')
    assert 'usage == "secondhand dagger" || usage == "parry"' in s
    assert 'return random(200) < me->query_skill(art_id, 1) ? 3 : 2;' in s


def test_quest_npcs():
    s = read('d/chin/npc/yu_shao_me.c')
    assert 'set("title", "女兒村弟子");' in s
    assert '"小雪雪"' in s and '"武功"' in s and '/obj/money/gold' in s
    for say in re.findall(r'"say ([^"]*)"', s):
        assert '\\n' not in say
    assert '"功夫"' in s and 'call_out("tell_rat_timid", PAUSE, who);' in s
    assert 'who->set_temp(Q_ASKED, 1);' in s.split('void tell_rat_ask')[1].split('int accept_object')[0]
    assert 'who->delete_temp(Q_ASKED);' in s.split('int accept_object')[1].split('void drop_tendon')[0]
    assert '女兒村的匕法不適合妳，妳學了也練不來。' in s and '還是讓我給" + you(who) + "點報酬答謝吧。' in s
    r = read('d/chin/npc/golden_rat.c')
    assert '({ "小雪雪", "女兒村", "語小梅" })' in r and 'bound_rat' in r
    assert '#define WAIT        10' in r and '（你或許該提提語小梅來的地方）' in r
    assert '（你或許可以說出牠主人的名字來吸引牠）' in r


def test_old_ox_whistle_rules():
    s = read('d/chin/r14.c')
    assert 'hour >= 9 && hour < 15' in s and 'Q_ASKED' in s
    assert 'if( !objectp(ox) ) ox_spawned = 0;' in s


def test_help_files():
    for f in ('rightdagger', 'leftdagger'):
        h = read('docs/help/%s.txt' % f)
        assert h.startswith('【任務背景】') and '◎ 女兒村匕法' in h
    for f in ('thief.longye', 'thief.yin'):
        h = read('docs/help/%s.txt' % f)
        assert 'help rightdagger' in h and 'help leftdagger' in h
