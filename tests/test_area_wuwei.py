from pathlib import Path
from placement import current
import json
import re
import unicodedata

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
W = MUD / 'd' / 'wuwei'
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east', 'northeast': 'southwest',
       'southwest': 'northeast', 'up': 'down', 'down': 'up', 'westup': 'eastdown', 'eastdown': 'westup'}
# 舊資料全文引用的房間不受行數限制（點兵臺）。
LEGACY = {'muster'}
ROOMS = ['road1', 'road2', 'road3', 'road4', 'road5', 'road6', 'road7', 'road8', 'gate', 'recruit', 'yard_e',
         'yard', 'yard_w', 'muster', 'road_c', 'road_e', 'road_w', 'tent_main', 'tent_staff', 'armory',
         'hospital', 'kitchen', 'granary', 'stable', 'barracks', 'prison', 'tower']
SAFE = {'kitchen', 'hospital', 'barracks'}


def read(p):
    return current(p).read_text(encoding='utf-8')


def exits(name):
    m = re.search(r'set\("exits", \(\[(.*?)\]\)\);', read(W / (name + '.c')), re.S)
    return {d: (t if rel == '' else '/d/wuwei/' + t)
            for d, rel, t in re.findall(r'"([a-z]+)" : (__DIR__)?"([^"]+)"', m.group(1))}


def long_text(name):
    return re.search(r'@LONG\n(.*?)\nLONG', read(W / (name + '.c')), re.S).group(1)


def test_rooms_exist_and_area():
    assert sorted(p.stem for p in W.glob('*.c') if p.parent == W and p.stem in ROOMS) == sorted(ROOMS)
    assert len(ROOMS) == 27
    for r in ROOMS:
        s = read(W / (r + '.c'))
        area = '水嵐縣' if re.fullmatch(r'road\d', r) else '武威軍營'
        assert f'set("map/area", "{area}");' in s, r


def test_exits_are_two_way():
    for r in ROOMS:
        for d, t in exits(r).items():
            if t.startswith('/d/swaylan/'):
                continue
            assert exits(t.rsplit('/', 1)[1]).get(OPP[d]) == '/d/wuwei/' + r, (r, d, t)


def test_connection_to_swaylan_south_gate():
    assert exits('road1')['north'] == '/d/swaylan/south_gate'
    assert '"south" : "/d/wuwei/road1"' in read(MUD / 'd/swaylan/south_gate.c')
    assert exits('road8')['west'] == '/d/wuwei/gate'


def test_camp_layout():
    assert exits('gate') == {'east': '/d/wuwei/road8', 'west': '/d/wuwei/yard_e', 'south': '/d/wuwei/recruit'}
    assert exits('yard_w')['westup'] == '/d/wuwei/muster' and exits('muster') == {'eastdown': '/d/wuwei/yard_w'}
    assert exits('tent_main')['up'] == '/d/wuwei/tower' and exits('tower') == {'down': '/d/wuwei/tent_main'}
    assert exits('armory') == {'west': '/d/wuwei/tent_staff', 'south': '/d/wuwei/hospital'}
    assert exits('prison') == {'north': '/d/wuwei/barracks'}


def test_safe_rooms_and_layers():
    for r in ROOMS:
        assert ('set("no_fight", 1);' in read(W / (r + '.c'))) == (r in SAFE), r
    assert 'set("map/layer", "點兵臺");' in read(W / 'muster.c')
    assert 'set("map/layer", "箭樓");' in read(W / 'tower.c')


NO_LINE_START = '﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…'


def wrapped_widths(text, width=70, first=4):
    widths = [first]
    for ch in text:
        w = 2 if unicodedata.east_asian_width(ch) in 'WF' else 1
        if widths[-1] + w > width and ch not in NO_LINE_START:
            widths.append(0)
        widths[-1] += w
    return widths


def test_description_length():
    for r in ROOMS:
        widths = wrapped_widths(long_text(r))
        assert max(widths) <= 70, (r, widths)
        if r not in LEGACY:
            assert len(widths) in (3, 4) and widths[-1] >= 12, (r, widths)


def test_no_command_hints_or_levels_in_long():
    hint = re.compile(r'[（(][^（）()\n]{1,14}[）)]|[a-z]{3,}|[0-9一二三四五六七八九十]+級')
    for r in ROOMS:
        assert not hint.search(long_text(r)), r
    assert '匾額' not in long_text('gate') and '軍旗' in long_text('gate')


def test_no_time_or_weather_words():
    bad = re.compile(r'清晨|早晨|黃昏|傍晚|夜裡|夜裏|月光|下雨|下雪|大風|夕陽|朝陽')
    for r in ROOMS:
        assert not bad.search(long_text(r)), r


def test_web_map():
    g = json.loads(read(ROOT / 'web/world_static_map.json'))
    nodes = {n['id']: n for n in g['nodes']}
    for r in ROOMS:
        n = nodes['/d/wuwei/' + r]
        assert n['area'] == ('水嵐縣' if re.fullmatch(r'road\d', r) else '武威軍營')
    assert nodes['/d/wuwei/muster'].get('layer') == '點兵臺' and nodes['/d/wuwei/tower'].get('layer') == '箭樓'
    edges = {(e['from'], e['direction'], e['to']) for e in g['edges']}
    assert ('/d/swaylan/south_gate', 'south', '/d/wuwei/road1') in edges
    for r in ROOMS:
        for d, t in exits(r).items():
            assert ('/d/wuwei/' + r, d, t) in edges, (r, d, t)
    # 同一圖層不能有兩間房重疊
    seen = {}
    for n in g['nodes']:
        key = (n['x'], n['y'], n.get('layer'))
        if n['id'].startswith('/d/wuwei/'):
            assert key not in seen, (n['id'], seen.get(key))
            seen[key] = n['id']


# ---------------------------------------------------------------------------
# 物品、NPC、技能、說明檔（docs/WUWEI_RANK_AND_GEAR.md、docs/AREA_WUWEI.md）

NPC = W / 'npc'
OBJ = W / 'npc' / 'obj'
SETS = {'wuwei': 1, 'elite': 4, 'tiger': 6, 'zhenyue': 8}
PARTS = ['helm', 'armor', 'bracers', 'leggings', 'boots', 'belt', 'pike']
ARMOR = {  # 部位: (四套的防禦力, 四套的標價（兩）)
    'helm': ([4, 9, 14, 20], [20, 80, 220, 450]),
    'armor': ([12, 24, 32, 40], [80, 250, 520, 900]),
    'bracers': ([4, 10, 15, 22], [20, 90, 220, 400]),
    'leggings': ([4, 10, 15, 22], [25, 100, 240, 420]),
    'boots': ([4, 10, 15, 22], [25, 100, 240, 420]),
    'belt': ([3, 6, 10, 14], [15, 60, 150, 250]),
}
PIKE = {'wuwei': ((4, 10, 80, 3), 120), 'elite': ((5, 10, 100, 4), 250), 'tiger': ((4, 14, 90, 5), 520),
        'zhenyue': ((5, 13, 100, 8), 950)}


def test_gear_numbers_match_design():
    for i, s in enumerate(SETS):
        for part, (arm, price) in ARMOR.items():
            f = read(OBJ / f'{s}_{part}.c')
            assert f'"armor": {arm[i]},' in f, (s, part)
            assert f'set("value", {price[i] * 100});' in f, (s, part)
        f = read(OBJ / f'{s}_pike.c')
        d, p = PIKE[s]
        assert 'init_damage(%d, %d, %d, %d, "twohanded pike");' % d in f, s
        assert f'set("value", {p * 100});' in f, s


def test_gear_extra_properties():
    assert '"parry": 5' in read(OBJ / 'elite_armor.c') and '"parry": 15' in read(OBJ / 'zhenyue_armor.c')
    assert '"attack": 15' in read(OBJ / 'zhenyue_bracers.c') and '"twohanded pike": 5' in read(OBJ / 'zhenyue_bracers.c')
    assert '"con": 2' in read(OBJ / 'zhenyue_belt.c') and '"cor": 2' in read(OBJ / 'zhenyue_helm.c')
    assert '"parry": 15' in read(OBJ / 'zhenyue_pike.c') and '"attack": 15' in read(OBJ / 'zhenyue_pike.c')


def test_army_pike_is_bound_and_slightly_stronger_than_shop():
    s = read(OBJ / 'army_pike.c')
    assert 'set("no_drop"' in s and 'set("no_steal", 1);' in s and 'query_autoload()' in s
    assert 'if( owner_id && (!objectp(dest) || !userp(dest) || dest->query("id") != owner_id) )' in s
    stages = re.findall(r'\(\{ (\d+), (\d+), +(\d+), +(\d+), +(\d+), (\d+), "(武威[^"]+槍)"', s)
    assert [x[6] for x in stages] == ['武威制式槍', '武威銳士槍', '武威虎賁槍', '武威鎮嶽槍']

    def avg(m, r, f):
        return m * (1 + r) / 2 + f
    shop = [avg(*PIKE[k][0][0:2], PIKE[k][0][3]) for k in SETS]
    mine = [avg(int(x[0]), int(x[1]), int(x[3])) for x in stages]
    assert all(a > b for a, b in zip(mine, shop)), (mine, shop)   # 略高於商店同階
    assert all(a - b <= 4 for a, b in zip(mine, shop))


def test_suihen_pike_strongest_and_replacement():
    s = read(OBJ / 'suihen_pike.c')
    assert 'inherit F_UNIQUE;' in s and 'init_damage(5, 17, 150, 12, "twohanded pike");' in s
    assert '"parry": 20' in s and '"attack": 20' in s and '"cor": 2' in s
    b = read(OBJ / 'bailian_pike.c')
    assert 'init_damage(5, 14, 100, 9, "twohanded pike");' in b and '"parry": 15' in b and '"attack": 10' in b
    z = read(NPC / 'tsung_dingyuan.c')
    assert 'carry_object("/d/wuwei/npc/obj/suihen_pike")' in z and 'bailian_pike' in z   # 照蔚楓的寫法
    # 歲痕槍的平均傷害比現有最強的槍（4、20、150、10 → 52）高
    assert 5 * (1 + 17) / 2 + 12 > 4 * (1 + 20) / 2 + 10


def test_rank_table_and_salary():
    s = read(W / 'rank.c')
    assert '"侍衛", "守備", "游擊", "參領", "參將", "副將", "統領", "總兵", "將軍", "都督"' in s
    assert '0, 0, 1000, 4000, 12000, 30000, 50000, 80000, 120000, 170000, 250000' in s
    assert '0, 20, 40, 80, 150, 300, 4, 6, 10, 15, 25' in s
    assert 'r <= 5 ? "/obj/money/silver" : "/obj/money/gold"' in s


def test_quartermaster_gates_and_pay_once_per_age():
    s = read(NPC / 'sun_jigu.c')
    for k, r in SETS.items():
        for part in PARTS:
            assert f'"/d/wuwei/npc/obj/{k}_{part}" : {r},' in s and f'"/d/wuwei/npc/obj/{k}_{part}" : 20,' in s
    assert 'age <= who->query("wuwei/pay_age")' in s and 'who->set("wuwei/pay_age", age);' in s
    assert '今年的餉您已經領過了，等明年再來吧。' in s


def test_recruit_conditions():
    s = read(W / 'obj' / 'recruit_stone.c')
    assert '#define CON_NEEDED 18' in s and '#define INT_NEEDED 18' in s
    assert 'me->query_attr("con", 1) < CON_NEEDED || me->query_attr("int", 1) < INT_NEEDED' in s   # 裸身
    assert 'me->query("gender") != "male"' in s and 'origin_class == "soldier"' in s
    assert 'me->set("soldier/from_fighter", 1);' in s and 'me->set_skill("powerblow", 1);' in s


def test_npc_roster_and_power():
    expect = {'tsung_dingyuan': (50, 'A'), 'fan_tieshan': (45, 'A'), 'jiang_changying': (40, 'A'),
              'lu_zhaoyuan': (30, 'B'), 'han_muzhi': (35, 'B'), 'sun_jigu': (25, 'B'), 'captain': (40, 'B'),
              'soldier': (35, 'C'), 'gate_guard': (35, 'C'), 'hua_jisheng': (25, 'C'), 'lao_chung': (20, 'C'),
              'lao_wan': (15, 'C'), 'waiter': (10, 'C'), 'spy': (30, 'B')}
    for n, (lv, pw) in expect.items():
        s = read(NPC / (n + '.c'))
        assert f'set_level({lv});' in s and f'set_power("{pw}");' in s, n
    # 舊站 NPC 一律不用
    for n in ('lu_fei', 'du_yu'):
        assert not (NPC / (n + '.c')).exists()


def test_room_objects_exist():
    for r in ROOMS:
        s = read(W / (r + '.c'))
        for p in re.findall(r'"(/d/wuwei/[a-z_/]+)" : \d+', s):
            assert (MUD / (p.lstrip('/') + '.c')).exists(), (r, p)


def test_skills_and_command():
    for n in ('wuwei_pike', 'wuwei_grapple', 'tiger_array', 'iron_wall_steps'):
        assert (MUD / 'daemon/skill' / (n + '.c')).exists()
    p = read(MUD / 'daemon/skill/wuwei_pike.c')
    assert 'usage == "twohanded pike" || usage == "parry"' in p and 'return 3;' in p and 'return 2;' in p
    assert 'query_learn("heavy_parry")) return 1;' in p.replace('( ', '(').replace(' )', ')') or 'heavy_parry' in p
    assert '"你終於練成了武威槍法。\\n"' in p
    g = read(MUD / 'daemon/skill/wuwei_grapple.c')
    assert '"你終於練成了擒拿術。\\n"' in g and 'MERIT_NEEDED 50000' in g and 'art_entry     = 10;' in g
    t = read(MUD / 'daemon/skill/tiger_array.c')
    assert 'MERIT_NEEDED 30000' in t and 'usage == "strategy"' in t and 'tactic_action' in t
    assert 'gain_exp(me, team)' in t and 'improve_skill_exact("tiger_array"' in t and 'improve_skill_exact("strategy"' in t
    c = read(MUD / 'cmds/std/tactic.c')
    assert 'skill_mapped("strategy")' in c and 'tactic_action' in c
    i = read(MUD / 'daemon/skill/iron_wall_steps.c')
    assert 'FACTION "soldier.wuwei"' in i and 'usage == "dodge"' in i
    zh = read(MUD / 'data/chinese.o')
    for k, v in (('strategy', '戰術兵法'), ('tiger_array', '虎賁陣訣'), ('wuwei_pike', '武威槍法'),
                 ('wuwei_grapple', '擒拿術'), ('iron_wall_steps', '鐵壁身法')):
        assert f'"{k}":"{v}"' in zh


def test_help_files():
    h = MUD / 'docs/help'
    for n in ('soldier.wuwei', 'wuwei_pike', 'wuwei_grapple', 'tiger_array', 'iron_wall_steps', 'strategy'):
        s = read(h / (n + '.txt'))
        for line in s.splitlines():
            plain = re.sub(r'\x1b\[[0-9;]*m', '', line)
            w = sum(2 if unicodedata.east_asian_width(c) in 'WF' else 1 for c in plain)
            assert w <= 76, (n, plain)
    for n in ('wuwei_pike', 'wuwei_grapple', 'tiger_array', 'iron_wall_steps', 'strategy'):
        assert '\x1b[1;33m◎' in read(h / (n + '.txt')), n
    # help 首頁的門派改列在 help classes（docs/help/classes.txt）。
    assert 'soldier.wuwei' in read(h / 'classes.txt')


def test_task_three_clues():
    g = read(W / 'granary.c')
    assert '焦黑的麻袋底下好像壓著什麼，翻找 (search) 一下也許有發現。' in g
    assert '鬆軟的泥地上留著幾個清晰的鞋印，鞋底是一道道橫紋，\\n' in g
    s = read(W / 'stable.c')
    assert '最靠邊的一格馬槽，草料堆得比別格高出一截，\\n' in s and '翻找 (search) 一下也許有發現。' in s
    assert '牆角整齊地擺著一排雜役換下的布靴，\\n' in read(W / 'kitchen.c')
    assert '名冊上每個名字旁都有一行簽押的小字，字跡各異，\\n' in read(W / 'tent_staff.c')
    sp = read(NPC / 'spy.c')
    assert '他的靴底釘著鐵釘，走起路來喀喀作響。' in sp
    h = read(NPC / 'han_muzhi.c')
    assert '#define MERIT_REWARD 2500' in h and 'who->set_learn(SKILL_ID, 1);' in h
    assert 'who->query("custom_faction") != FACTION' in h


def test_task_one_data():
    s = read(NPC / 'fan_tieshan.c')
    for ev in ('/d/oldpine/npc/obj/plate_gauntlets', '/d/swaylan/forest/npc/obj/bi_jade_armor',
               '/d/swaylan/forest/npc/obj/dragon_tiger_axe', '/d/swaylan/forest/npc/obj/needle_sword',
               '/d/lee/npc/obj/black_stone_axe', '/custom/weapon/blunt/black_iron_hammer'):
        assert '"' + ev + '"' in s, ev
        assert (MUD / (ev.lstrip('/') + '.c')).exists() or current(ev).exists(), ev
    assert '#define TALLY_COUNT 10' in s
    t = read(OBJ / 'tiger_tally.c')
    assert '"armor": 10' in t and '"attack": 10' in t and '"move": 20' in t and 'soldier.wuwei' in t


def test_surgeon_fee():
    s = read(NPC / 'hua_jisheng.c')
    assert '#define FEE 2500' in s and 'gain_score("military service", -FEE)' in s and 'gain_score("reputation", -FEE)' in s


def test_tea_jar_and_food():
    assert 'set_name("茶缸"' in read(W / 'obj/tea_jar.c')
    b = read(OBJ / 'braised_beef.c')
    assert '滷牛肉' in b and 'set("heal_kee", 15);' in b
    w = read(NPC / 'waiter.c')
    for g in ('"/obj/food/manto"', '"/obj/food/pork"', '"/d/wuwei/npc/obj/noodle"', '"/d/wuwei/npc/obj/braised_beef"'):
        assert g in w


def test_plate_gauntlets():
    g = read(MUD / 'd/oldpine/npc/obj/plate_gauntlets.c')
    assert '"armor": 3,' in g and '"str": 1,' in g and 'inherit F_HAND_EQ;' in g
    assert 'set("value", 14000);' in g and '彪' not in g.split('set_name')[1] and '徐' not in g.split('set_name')[1]   # 裝備上不放人名
    assert 'plate_gauntlets' in read(MUD / 'd/oldpine/npc/xue_biao.c')


def test_soldier_wuwei_help_follows_soldier_ber_layout():
    t = read(MUD / 'docs/help/soldier.wuwei.txt')
    b = read(MUD / 'docs/help/soldier.ber.txt')
    # 門派說明是精簡版（2026-12-16）：只列技能名稱、指令與 help <技能>，詳細數值在技能自己的說明檔
    for head in ('職業：', '條件：', '入伍：', '技能：', '◎ '):
        assert head in t and head in b
    for sk in ('powerblow', 'wuwei_pike', 'wuwei_grapple', 'tiger_array', 'iron_wall_steps'):
        assert f'（{sk}）' in t
        assert f'相關參考：help {sk}' in t
        detail = read(MUD / f'docs/help/{sk}.txt')
        for field in ('技能種類：', '學習條件：', '特殊能力：'):
            assert field in detail, (sk, field)
    for field in ('技能種類：', '學習條件：', '特殊能力：', '相關參考：'):
        assert t.count(field) >= 5, field
    assert 'tactic arrow' in t and 'tactic snake' in t and 'tactic circle' in t


def test_task_three_progress_survives_logout():
    """進度記在玩家身上（set/query，會存檔）；奸細與線索物品不會跟著存，所以每個斷點都要能接回來。"""
    h = read(NPC / 'han_muzhi.c')
    # 進度 4、5：奸細不在了（下線、重開機、時間到）就退回 4 並重放一個奸細
    assert 'case 4:\n    case 5:' in h
    assert 'who->set(GS_STAGE, 4);\n            spawn_spy(who);' in h
    # 進度 3 弄丟密信（下線時物品不存）：可以回馬廄再翻一次
    s = read(W / 'stable.c')
    assert 'if( stage != 2 && stage != 3 )' in s and 'if( stage == 2 ) who->set(GS_STAGE, 3);' in s
    # 進度 6 下線：回來向軍師問一次就領獎
    assert 'who->query(GS_STAGE) != 6' in h
    # 進度只用 set/query（不是 set_temp），才會存檔
    for f in ('han_muzhi.c', 'spy.c'):
        assert 'set_temp(GS_' not in read(NPC / f)
    assert 'set_temp(GS_' not in read(W / 'granary.c') and 'set_temp(GS_' not in s


def test_spy_hint_line():
    h = read(NPC / 'han_muzhi.c')
    assert '"say 一個個看仔細，留意他們腳上的靴子。"' in h
    assert '留意他們腳上的靴子。");' in h   # 進度 4 再問一次時也提醒
