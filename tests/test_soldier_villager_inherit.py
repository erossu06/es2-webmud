"""同時繼承村民檔與官兵檔的 NPC 要自己定義 accept_kill()（2026-12-19）。

村民檔（F_VILLAGER）與官兵檔（F_SOLDIER）都有 accept_kill()，兩邊同時繼承又沒有自己定義時，
驅動程式編譯會跳「accept_kill() inherited from both」警告，玩家走進房間就看得到。
"""
from pathlib import Path
import re

MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'


def test_villager_soldier_npcs_define_accept_kill():
    bad = []
    for p in MUD.rglob('*.c'):
        s = p.read_text(encoding='utf-8', errors='replace')
        if 'inherit F_VILLAGER;' in s and 'inherit F_SOLDIER;' in s:
            if not re.search(r'\bvoid\s+accept_kill\s*\(', s):
                bad.append(str(p.relative_to(MUD)))
    assert not bad, bad
