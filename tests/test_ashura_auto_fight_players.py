"""阿修羅與玩家照面也會主動比試，但不下殺手（使用者指示，2026-12-13）。"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source/upstream/mudlib'


def _start_ashura():
    text = (MUD / 'adm/daemons/combatd.c').read_text()
    return text[text.index('start_ashura (object me, object obj)'):text.index('// This function is to announce')]


def test_ashura_targets_players_too():
    body = _start_ashura()
    assert 'userp(obj)                // 只有阿修羅玩家對 NPC' not in body
    assert '!userp(me) || me == obj' in body
    init = (MUD / 'feature/char/attack.c').read_text()
    assert 'userp(this_object()) && this_player() != this_object()' in init


def test_ashura_only_spars_never_kills():
    body = _start_ashura()
    assert 'me->fight_ob(obj);' in body and 'obj->fight_ob(me);' in body
    assert 'kill_ob' not in body


def test_ashura_player_target_limits():
    body = _start_ashura()
    for s in ('!interactive(obj)', 'me->is_apprentice_of(obj)',
              'query_stat("fatigue") >= 80', 'obj->query_stat_current("kee") <= 0'):
        assert s in body
