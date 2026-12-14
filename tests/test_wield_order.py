"""武器握法排序：所有武器的 wield_as 一律「單握 -> 左握 -> 雙握」（使用者指示，2026-12-15）。

裝備系統（feature/equip.c 的 query_wield_types）本身就會照這個順序排列與試裝，
這項檢查讓武器檔裡的寫法也保持同一個順序，方便閱讀與維護。
"""
from pathlib import Path
import re

MUD = Path(__file__).resolve().parents[1] / 'source/upstream/mudlib'
WIELD_AS = re.compile(r'"wield_as"\s*,\s*\(\{(.*?)\}\)', re.S)


def group(t):
    if t.startswith('secondhand'):
        return 1
    if t.startswith('twohanded'):
        return 2
    return 0


def test_wield_as_order():
    bad = []
    for p in MUD.rglob('*.c'):
        if 'log' in p.relative_to(MUD).parts[:1]:
            continue
        s = p.read_text(encoding='utf-8', errors='replace')
        for m in WIELD_AS.finditer(s):
            ts = re.findall(r'"([^"]+)"', m.group(1))
            g = [group(t) for t in ts]
            if g != sorted(g):
                bad.append(f'{p.relative_to(MUD)}: {ts}')
    assert not bad, '握法要照「單握 -> 左握 -> 雙握」排列：\n' + '\n'.join(bad)


def test_equip_sorts_wield_types():
    s = (MUD / 'feature/equip.c').read_text(encoding='utf-8')
    assert 'query_wield_types()' in s
    assert 'return one + second + two;' in s
    assert 'query_wield_types()' in (MUD / 'cmds/std/identify.c').read_text(encoding='utf-8')
