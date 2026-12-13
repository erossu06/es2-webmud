"""被下殺手的玩家會自動還手（2026-12-13 使用者回報：老松林土匪出手，玩家只挨打不還手）。"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ATTACK = ROOT / 'source/upstream/mudlib/feature/char/attack.c'


def test_kill_ob_makes_player_victim_fight_back():
    text = ATTACK.read_text()
    body = text[text.index('kill_ob (object ob)'):text.index('// charge_ob()')]
    assert 'if( userp(ob) && !ob->is_fighting(this_object()) )' in body
    assert 'ob->fight_ob(this_object());' in body
    # 只是應戰，不替玩家下殺手
    assert 'ob->kill_ob(this_object())' not in body
