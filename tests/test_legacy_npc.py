from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
DIR = MUD / 'custom' / 'legacy_npc'
LIST = (ROOT / 'docs' / 'LEGACY_NPC_LIST.md').read_text(encoding='utf-8')
ROWS = re.findall(r'^\| (\d+) \| ([^|]+) \| ([^|]+) \| `([^`]+)` \| [^|]+ \| [^|]+ \| ([^|]+) \| (\d+) \| ([CBAS]) \| [^|]+ \| ([^|]+) \|$', LIST, re.M)
CLASS = {'武者': 'fighter', '軍人': 'soldier', '道士': 'taoist', '盜賊': 'thief', '平民': 'commoner',
         '書生': 'scholar', '方士': 'alchemist', '和尚': 'monk'}


def read(p):
    return p.read_text(encoding='utf-8')


# 已放進地圖的舊站 NPC 搬到所在區域的 npc 資料夾（2026-11-23，docs/NPC_ITEM_PLACEMENT.md），
# 檔案位置以清單的「檔案」欄為準。
FILES = {Path(r[3]).stem: MUD / r[3] for r in ROWS}


def npc(stem):
    return FILES[stem]


def test_all_listed_npcs_exist():
    assert len(ROWS) == 127
    assert len(FILES) == 127
    for stem, p in FILES.items():
        assert p.exists(), stem
    # 還沒放進地圖的留在 custom/legacy_npc/；放進地圖的在區域的 npc 資料夾。
    files = sorted(p.name for p in DIR.glob('*.c') if p.name not in ('legacy_npc.c', 'legacy_soldier.c'))
    assert files == sorted(p.name for p in FILES.values() if p.parent == DIR)
    for p in FILES.values():
        assert p.parent == DIR or p.parent.name == 'npc', p


def test_npc_settings_follow_list():
    for no, name, eid, f, cls, lv, tier, beh in ROWS:
        s = read(MUD / f)
        # 掛官兵檔的舊站 NPC 改繼承 legacy_soldier（它再繼承 legacy_npc 與官兵檔，2026-12-17）。
        assert 'inherit "/custom/legacy_npc/legacy_npc";' in s or 'inherit "/custom/legacy_npc/legacy_soldier";' in s, f
        # 不可同時直接繼承 legacy_npc 與官兵檔，否則編譯時會有 accept_fight／accept_kill 重複繼承的警告。
        assert not ('inherit "/custom/legacy_npc/legacy_npc";' in s and 'inherit "/feature/npc/soldier.c";' in s), f
        assert f'set_name("{name.strip()}", ({{ "{eid.strip().lower()}"' in s, f
        assert f'set_class("{CLASS[cls.strip()]}");' in s, f
        assert f'set_level({lv});' in s, f
        assert f'set_power("{tier}");' in s, f
        # 土匪檔（F_BANDIT）預設主動攻擊，不主動的土匪另設 peaceful（使用者指示，2026-12-17）。
        bandit = 'inherit "/feature/npc/bandit.c";' in s and 'set("attitude", "peaceful");' not in s
        assert ('set("attitude", "aggressive");' in s or bandit) == ('主動攻擊' in beh), f
        assert ('set("legacy_patrol", 1);' in s) == ('巡邏' in beh), f
        assert 'set_skill(' not in s or name.strip() in ('馬鍾聖', '軒轅劍月', '孟驚鴻', '吳長貴', '於蘭兼毅', '程槐', '正閒道長', '張霸', '利丰華'), f   # 利丰華：隱教三套武功與潛行（使用者定案，2026-12-16）；張霸：瘋虎刀法與瘋虎功 200（使用者指示，2026-12-13）；這七位另外設了技能（程槐：玄冰烈焰斧，2026-11-18；正閒道長：引神篇，2026-12-11）（各檔案內有註明來源）
        assert 'set_attr(' not in s or name.strip() in ('劉乙忘玄', '正閒道長', '張霸'), f   # 張霸膽識 45、力量 40、根骨 60（2026-12-13）； 劉乙忘玄根骨 60（使用者指示，2026-11-19）；正閒道長靈性 45、根骨 50（2026-12-10）


def test_user_decisions():
    aggressive = {6, 7, 8, 10, 16, 17, 19, 38, 41, 50, 51, 59, 60, 70, 124, 126}   # 124 張霸：使用者指示 2026-12-13 見人就動手；125 蕭秋山：使用者指示 2026-12-14 不主動攻擊
    assert {int(r[0]) for r in ROWS if '主動攻擊' in r[7]} == aggressive
    assert {int(r[0]) for r in ROWS if '巡邏' in r[7]} == {15, 16, 17, 19, 39}   # 21 劉乙忘玄 2026-12-09 搬到青邪宮坐鎮，不再巡邏；80 武道通 2026-11-16 搬回武陀灸堂，不再巡邏；39 雷同放白雲觀巡邏
    assert '"si-ma lei"' in read(npc('si_ma_lei'))
    assert '"madam han"' in read(npc('madam_han'))
    assert 'set_class("commoner");' in read(npc('yen_she'))
    s = read(npc('guard_of_hell'))
    assert 'set_race("headless");' in s and 'set_class("fighter");' in s and 'set_level(30);' in s
    assert '/obj/area/obj/bastardsword' in read(npc('lieutenant'))
    assert '/obj/books/strange_tales_of_the_celestial_court' in read(npc('ou_yang_zhi'))


def test_new_items():
    s = read(MUD / 'd/npc/obj/green_cloth.c')
    assert '"green cloth"' in s and '"armor": 3' in s and '"spi": 1' in s and '"int": 1' in s
    assert 'green_cloth' in read(npc('yaksa'))
    s = read(MUD / 'd/snowkeep/npc/obj/heart_armor.c')
    assert '"heart armor"' in s and '"armor": 8' in s and '"cps": 1' in s
    assert 'heart_armor' in read(npc('hsu_yen_chih'))


def test_base_behaviour():
    s = read(DIR / 'legacy_npc.c')
    # 主動攻擊改用系統的 attitude "aggressive"（使用者指示，2026-12-17）。
    assert 'legacy_aggressive' not in s and 'kill_ob' not in s
    assert '#define PATROL_INTERVAL 4' in s and '#define PATROL_CHANCE   10' in s
    assert 'room->query("map/area") == area' in s


def test_carried_items_exist():
    for f in FILES.values():
        for path in re.findall(r'carry_object\("([^"]+)"\)', read(f)):
            assert (MUD / (path.lstrip('/') + '.c')).exists(), (f.name, path)
