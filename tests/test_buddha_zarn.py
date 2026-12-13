import re
from pathlib import Path

# 慈顏除障手與二念老僧「一跪一掌之諾」（使用者定案，2026-12-11；docs/martial_arts/共通_慈顏除障手.md）。
ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'


def read(p):
    # 說明檔標題列有 HIY 色碼，比對內容時先去掉
    return re.sub(r'\x1b\[[0-9;]*m', '', (MUD / p).read_text(encoding='utf-8'))


def test_skill_moves_and_strength():
    s = read('daemon/skill/buddha_zarn.c')
    assert 'art_id    = "buddha_zarn";' in s and 'art_usage = "unarmed";' in s
    assert 'art_name_color = HIY;' in s
    names = re.findall(r'"name": "([^"]+)"', s)
    assert names == ['拈花問心', '梵音渡厄', '步步生蓮', '怒目降魔', '佛也發火', '醍醐灌頂']
    # 六個招名之間不用重複的字（「步步生蓮」本身的疊字不算）
    chars = ''.join(''.join(sorted(set(n))) for n in names)
    assert len(set(chars)) == len(chars)
    bonus = [int(x) for x in re.findall(r'"bonus": (\d+), "damage_type"', s)[:6]]
    assert sum(bonus) / 6 > 18   # 約門派徒手（黑山八卦掌）的 110%
    assert 'art_entry        = 25;' in s


def test_learn_conditions():
    s = read('daemon/skill/buddha_zarn.c')
    body = s[s.index('int valid_learn(object me)'):]
    body = body[:body.index('\n}\n')]
    assert '"gender") != "male"' in body and 'query_stat_maximum("kee") < 120' in body
    assert 'query_attr("wis") < 24' in body
    assert 'query_class' not in body and 'query_race' not in body


def test_specials():
    s = read('daemon/skill/buddha_zarn.c')
    assert '#define SMASH_LEVEL    100' in s and '#define SMASH_CHANCE    15' in s and '#define SMASH_PCT      150' in s
    assert '#define LEAF_LEVEL     120' in s and '#define LEAF_PCT_MIN    25' in s and '#define LEAF_PCT_MAX    37' in s
    assert 'HIR "$N臉上慈容倏地一斂﹐" HIW "「碎 骨 痛 心 打」" HIR' in s
    # 多羅葉掌：空一行，HIG 起手句；打幾掌就報幾次體力狀態（使用者定案，2026-12-11）
    assert '"\\n" HIG "$N雙掌合十復又一分﹐使出慈顏除障手的絕學「多羅葉掌」！\\n" NOR' in s
    assert 'if( objectp(opponent) ) show_status(opponent, kee_ratio(opponent));' in s
    assert 'n = 1 + random(me->query_attr("wis") / 6 + 1);' in s
    assert '#define LEAF_MAX         6' in s and 'if( n > LEAF_MAX ) n = LEAF_MAX;' in s
    assert 'HIT_NO_ARMOR' not in s.split('void do_leaf_palms')[1].split('\n}\n')[0]
    assert 'return random(100) < me->query_attr("wis");' in s
    assert 'HIT_NO_PARRY | HIT_SILENT' in s
    # 多羅葉掌在打中之後才判斷；沒有施展指令
    assert 'if( damage > 0 && can_follow(me, opponent) && leaf_triggered(me, opponent) )' in s
    assert 'perform_action' not in s


def test_bonze_quest():
    s = read('d/chin/npc/eaname_old_bonze.c')
    assert 'add_action("do_kneel", "kneel");' in s
    assert '#define TICK        2' in s and '#define WAIT_YES    60' in s
    assert '#define MIN_KEE     120' in s and '#define STAGE2_ROLL 20' in s
    assert 'int dmg = 100 - random(who->query_attr("wis"));' in s
    assert 'random(who->query_attr("wis")) > STAGE2_ROLL' in s
    assert 'n = 50 + random(who->query_attr("wis"));' in s
    assert 'who->supplement_stat("gin", n);' in s and 'who->supplement_stat("kee", n);' in s
    assert 'who->improve_skill_exact(QUEST_SKILL, 1);' in s
    assert 'set_leader(who);' in s and 'guard_ob(who);' in s
    # 三拜：第一拜骰慧根才設進度，第二拜不骰，拜完第三拜之後只跑第三拜
    assert 'if( random(who->query_attr("wis")) > STAGE2_ROLL ) who->set(Q_STEP, 1);' in s
    assert 'who->set(Q_STEP, 2);' in s
    assert 'if( me->query(Q_STAGE) >= 2 || me->query(Q_STEP) >= 2 ) {' in s
    assert 'start(me, me->query(Q_STEP) == 1 ? second_steps() : first_steps());' in s
    for line in ['老衲並無意傷人', '又是何苦來受老衲這一跪一掌之諾', '我不入地獄﹐還有誰肯入呢',
                 '「普心斷慾咒」來消你心中魔障好嗎', '飯囊一棄﹐方知佛心', '三萬六千個毛孔無不舒服',
                 '再挨老衲一掌只怕撐不住了']:
        assert line in s, line
    # 二念老僧的動作敘述一行到底，不自動折行
    for mv in re.findall(r'message_vision\(.*\);', s):
        assert mv.endswith(', 1);'), mv
    # NPC 說話一句一行，不斷行
    for say in re.findall(r'"say ([^"]*)"', s):
        assert '\\n' not in say


def test_help_and_docs():
    h = read('docs/help/buddha_zarn.txt')
    assert h.startswith('【任務背景】') and '\n◎ 慈顏除障手（buddha_zarn）' in h
    assert '任務起始：青邪宮 八穴鬼徑氣穴房 二念老僧' in h and 'enable unarmed with buddha_zarn' in h
    assert '練成等級：25 級' in h
    assert (ROOT / 'docs/martial_arts/共通_慈顏除障手.md').exists()


if __name__ == '__main__':
    for name, fn in list(globals().items()):
        if name.startswith('test_') and callable(fn):
            fn()
    print('ok')
