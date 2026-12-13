import re
from pathlib import Path

# 廚燒七訣任務（使用者定案，2026-12-11；docs/martial_arts/共通_廚燒七訣.md「任務」）。
MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'


def read(p):
    return re.sub(r'\x1b\[[0-9;]*m', '', (MUD / p).read_text(encoding='utf-8'))


def test_mist_marks_player():
    s = read('d/chin/z12.c')
    assert 'me->set_temp("chin/green_mist", 1);' in s


def test_toad_needs_mist():
    s = read('d/chin/j48.c')
    assert 'if( !me->query_temp("chin/green_mist") ) {' in s
    assert '始終不肯冒出頭來' in s and 'toad = new(TOAD);' in s



def test_toad_once_per_round():
    # 每輪重生只出現一隻；叫出來才用掉霧氣記號（使用者定案，2026-12-13）。
    s = read('d/chin/j48.c')
    body = s[s.index('int do_touch'):s.index('void reset()')]
    assert body.index('if( toad_spawned )') < body.index('toad = new(TOAD);')
    assert body.index('toad = new(TOAD);') < body.index('me->delete_temp("chin/green_mist");')
    assert body.count('delete_temp') == 1
    assert '沼底的毒物似乎才剛被除去。' in body and '鼓著肚子死死地瞪著你' in body
    reset = s[s.index('void reset()'):]
    assert '::reset();' in reset and 'if( !objectp(toad) ) toad_spawned = 0;' in reset

def test_cook_quest():
    s = read('d/chin/npc/mowen_cook.c')
    assert '#define QUEST_SKILL "sevencook"' in s and '"/d/chin/npc/obj/poison_frog_meat"' in s
    assert 'query_class' not in s and 'query_race' not in s   # 全職業、全種族
    assert 'strsrch(msg, "毒蛤")' in s and 'who->improve_skill_exact(QUEST_SKILL, 1);' in s
    for line in ['毒蛤蒸清雪', '忘玄兄又出難題給我了。', '古牆內的霧氣', '太危險了！',
                 '可得小心牠的毒液呀！', '現在我就把心法完全傳授予你。', '(老莫將廚燒七訣的心法背誦給了你)']:
        assert line in s, line
    assert (MUD / 'd/chin/npc/obj/poison_frog_meat.c').exists()
    assert 'poison_frog_meat' in read('d/chin/npc/ghost_toad.c')


def test_help_file():
    h = read('docs/help/sevencook.txt')
    assert h.startswith('【任務背景】') and '\n◎ 廚燒七訣（sevencook）' in h
    assert '任務起始：青邪宮哭笑門大廚房 老莫' in h and 'enable unarmed with sevencook' in h
