# 主動攻擊統一用系統的 attitude "aggressive"，看得見玩家就一定下殺手（使用者指示，2026-12-17）。
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'


def read(p):
    return Path(p).read_text(encoding='utf-8')


def test_start_aggressive_always_attacks():
    s = read(MUD / 'adm/daemons/combatd.c')
    body = s.split('start_aggressive (object me, object obj)', 1)[1].split('\n}', 1)[0]
    # 拿掉「氣比對方少不出手」與膽識、定力擲骰。
    assert 'query_stat("kee")' not in body and 'query_attr("cor")' not in body and 'random(' not in body.split('message_vision')[0]
    assert 'me->is_fighting(obj)' in body and 'environment(me)->query("no_fight")' in body
    assert 'me->kill_ob(obj);' in body and 'aggressive_msg[random(sizeof(aggressive_msg))]' in body
    # NPC 不會主動打 NPC。
    assert 'if( !userp(me) && !userp(obj) ) return;' in s
    # attack.c 的 init()：NPC 自己看得見對方才出手。
    a = read(MUD / 'feature/char/attack.c')
    assert 'case "aggressive":' in a and 'if( this_player()->visible(this_object()) )' in a


def test_no_npc_writes_own_aggression():
    # 除了黃十四娘（不打陰風門弟子）之外，NPC 不再自己在 init() 裡下殺手，也不再用 legacy_aggressive。
    for p in list((MUD / 'd').rglob('*.c')) + list((MUD / 'custom').rglob('*.c')):
        s = p.read_text(encoding='utf-8', errors='ignore')
        assert 'legacy_aggressive' not in s, p
        m = re.search(r'void init\(\)\n\{\n(.*?)\n\}', s, re.S)
        if m and 'kill_ob(ob);' in m.group(1) and 'set_name(' in s:
            assert p.name in ('huang.c',), p
