from pathlib import Path

ROOT = Path(__file__).resolve().parents[1] / "source/upstream/mudlib"


def test_concentrate_adds_half_of_current_awareness():
    s = (ROOT / "cmds/std/concentrate.c").read_text(encoding="utf-8")
    assert 'bonus = me->query_ability("awarness") / 2;' in s
    assert '"apply":  ([ "awarness": bonus ])' in s
    assert "#define SEN_COST      20" in s
    assert "#define TICKS         30" in s


def test_concentrate_condition_uses_shared_timer():
    s = (ROOT / "daemon/condition/concentrate.c").read_text(encoding="utf-8")
    assert 'inherit "/daemon/condition/wuto_effect";' in s


def test_sneak_uses_full_move_ability():
    s = (ROOT / "cmds/std/sneak.c").read_text(encoding="utf-8")
    assert 'me->query_ability("move")' in s
    assert 'me->query_skill("move")' not in s
