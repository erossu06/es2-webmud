import re
from pathlib import Path

# perform 先判斷施展的技能屬於哪一類，再決定要檢查什麼、說什麼（使用者指示，2026-12-16）：
# 只有兵器類的技能種類才要求手持兵器；閃躲步法等的絕招不會被要求裝備武器。
MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'
SRC = (MUD / 'cmds/std/perform.c').read_text(encoding='utf-8')


def body(name):
    # 跳過開頭的函式宣告，取真正的函式內容
    m = re.search(r'\nint ' + name + r'\([^;{]*\)\s*\{', SRC)
    s = SRC[m.end():]
    return s[:s.index('\n}\n')]


def test_dispatch_by_category():
    main = body('main')
    assert 'if( is_usage(martial_skill) )' in main
    assert 'return perform_by_art(me, martial_skill, act, target);' in main
    assert 'query_temp("weapon/' not in main


def test_weapon_check_only_for_weapon_usages():
    usage = body('perform_by_usage')
    assert 'if( is_weapon_usage(usage) && !me->query_temp("weapon/" + usage) )' in usage
    weapons = SRC[SRC.index('private string *weapon_usages'):SRC.index('private string *other_usages')]
    others = SRC[SRC.index('private string *other_usages'):SRC.index('int is_weapon_usage')]
    for u in ('"dodge"', '"parry"', '"unarmed"', '"force"'):
        assert u in others and u not in weapons
    # 武功名稱的絕招不檢查兵器（由武功自己判斷）
    assert 'weapon' not in body('perform_by_art')


def test_messages_do_not_mention_commands():
    for name in ('perform_by_usage', 'perform_by_art'):
        for line in body(name).splitlines():
            if 'notify_fail(' in line:
                assert 'enable' not in line and 'perform' not in line, line
