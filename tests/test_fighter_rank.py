from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FIGHTER = ROOT / "source/upstream/mudlib/daemon/class/fighter.c"
DOC = ROOT / "docs/RANK_TITLES.md"


def test_fighter_rank_titles_match_design_doc():
    src = FIGHTER.read_text(encoding="utf-8")
    doc = DOC.read_text(encoding="utf-8")
    for title in ("劍客", "劍士", "劍俠", "劍邪", "劍狂", "刀王", "遊俠", "伏魔杖",
                  "豪槍", "荒斧", "鎚霸", "劍聖", "刀鬼", "武林怪傑", "煞星"):
        assert f'"{title}"' in src
        assert title in doc


def test_fighter_rank_thresholds():
    src = FIGHTER.read_text(encoding="utf-8")
    assert "#define RANK_STAGE1         10000" in src
    assert "#define RANK_STAGE2         300000" in src
    assert "#define RANK_STAGE3         500000" in src
    assert "#define RANK_STAGE2_LEVEL   30" in src
    assert "#define RANK_STAGE3_LEVEL   50" in src
    assert "#define TALENT_CAP          180" in src
    assert "#define TALENT_COUNT        8" in src
    # 第三段不看重大惡行
    stage3 = src[src.index("if( art >= RANK_STAGE3 &&"):]
    stage3 = stage3[:stage3.index("return ({ line_titles[line][1]")]
    assert "mortal sin" not in stage3


def test_dagger_has_no_fighter_line():
    src = FIGHTER.read_text(encoding="utf-8")
    usages = src[src.index("static mapping line_usages"):src.index("// 第一段、第二段")]
    assert "dagger" not in usages


def test_taoist_rank_titles():
    src = (ROOT / "source/upstream/mudlib/daemon/class/taoist.c").read_text(encoding="utf-8")
    for title in ("道長", "道姑", "劍修", "仙師", "仙姑", "謫仙", "劍君", "道君",
                  "天師", "九天玄女", "混世魔王", "魔女", "符師", "符籙師"):
        assert f'"{title}"' in src
        assert title in DOC.read_text(encoding="utf-8")
    assert "#include <class_rank.h>" in src
