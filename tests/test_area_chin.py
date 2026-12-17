"""青邪宮（d/chin）：房間、出口、圖層、NPC、特殊指令與敘述（docs/AREA_CHIN.md）。"""
from pathlib import Path
import json
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
C = MUD / 'd' / 'chin'
DESIGN = json.loads((ROOT / 'docs' / 'maps' / 'qingxie_design.json').read_text(encoding='utf-8'))
ROOMS = {r['code']: r for r in DESIGN['rooms']}
MAZE = ['f12'] + ['maze%d' % i for i in range(2, 9)]   # 八穴鬼徑（docs/maps/八穴鬼徑與NPC.xlsx）
MAZE_OK = ['northeast', 'west', 'southeast', 'north', 'southwest', 'east', 'south', None]
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east', 'northeast': 'southwest',
       'southwest': 'northeast', 'northwest': 'southeast', 'southeast': 'northwest',
       'eastup': 'westdown', 'westdown': 'eastup', 'eastdown': 'westup', 'westup': 'eastdown',
       'northup': 'southdown', 'southdown': 'northup', 'southup': 'northdown', 'northdown': 'southup',
       'up': 'down', 'down': 'up'}
NO_LINE_START = '﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…'


def read(p):
    return Path(p).read_text(encoding='utf-8')


def room_src(code):
    return read(C / (code.lower() + '.c'))


def exits(code):
    m = re.search(r'set\("exits", \(\[(.*?)\]\)\);', room_src(code), re.S)
    return dict(re.findall(r'"([a-z]+)" : __DIR__"([^"]+)"', m.group(1)))


def wrap(s, width=70, first=4):
    lines, out, n, prev = [], ' ' * first, first, 0
    for ch in s:
        w = 2 if len(ch.encode()) > 1 else 1
        if ch == '\n':
            if prev > 1:
                continue
            ch = ' '
        prev = w
        if (w > 1 or ch == ' ') and n + w > width and ch not in NO_LINE_START:
            lines.append(out)
            out, n = '', 0
        if ch == ' ' and n == 0:
            continue
        out += ch
        n += w
    return lines + [out]


def test_rooms_exist_and_match_design():
    assert len(ROOMS) == 92
    assert sorted(p.stem for p in C.glob('*.c')) == sorted(set(c.lower() for c in ROOMS) | set(MAZE))
    extra = {'F14': {'north': 'f12'}}   # 設計表沒有的出口：傳武廳往北接橫骨房（2026-12-13）
    for code, r in ROOMS.items():
        want = {d: t.lower() for d, t in r['exits'].items()}
        want.update(extra.get(code, {}))
        assert exits(code) == want, code


def test_exits_are_symmetric():
    for code in ROOMS:
        if code == 'F12':   # 八穴鬼徑另外測（test_maze）
            continue
        for d, t in exits(code).items():
            if (code, d) in (('J12', 'up'), ('Z12', 'out')):    # H12 jump、Z14 enter 是指令出入
                continue
            assert exits(t).get(OPP[d]) == code.lower(), (code, d, t)


def test_only_link_is_taiyi():
    # 對外只開後山 N56 往西南接太乙觀叉路口（2026-12-10）；其他出口都留在青邪宮內。
    for code in ROOMS:
        for d, t in exits(code).items():
            if (code, d) == ('N56', 'southwest'):
                continue
            assert (C / (t + '.c')).exists(), (code, t)
    assert '"southwest" : "/d/taiyi/fork",' in room_src('N56')


def test_layers_and_area():
    two = {'F24', 'H24', 'J24'}
    under = {'F12', 'F14', 'F16', 'H12', 'H14', 'J14', 'L14', 'N14', 'P14', 'R14', 'T14', 'V14', 'X14', 'Z14', 'Z12'}
    for code in ROOMS:
        s = room_src(code)
        assert 'set("map/area", "青邪宮");' in s, code
        layer = re.search(r'set\("map/layer", "([^"]+)"\)', s)
        want = '二樓' if code in two else '地下' if code in under else '井底' if code == 'J12' else None
        assert (layer.group(1) if layer else None) == want, code


def test_text_style():
    for code, r in ROOMS.items():
        t = r['long']
        assert not re.search(r'[,!?:;]|\.\.|\s\S', t) or code == 'L42', (code, t)
        assert '等級' not in t, code
        assert code == 'L42' or t.strip(), code
    for code in ('J14', 'L14', 'N14', 'P14', 'T14', 'V14', 'X14'):
        w = wrap(ROOMS[code]['long'])
        assert len(w) == 2 and len(w[-1].strip()) * 2 > 30, code
    for code, r in ROOMS.items():
        if r['source'] == '新寫' and code not in ('J14', 'L14', 'N14', 'P14', 'T14', 'V14', 'X14'):
            assert 3 <= len(wrap(r['long'])) <= 4, code


def test_special_rooms():
    # 筆筒暗道（2026-12-13 改版）：N30 轉筆筒留記號 → F16 往北的暗道才顯現；走進 F14 清掉記號；F14 往北是一般出口
    assert 'set_temp("chin/pen_rolled", 1)' in room_src('N30')
    f16 = room_src('F16')
    assert 'query_temp("chin/pen_rolled")' in f16 and 'prop == "exits/north"' in f16
    assert 'query_leader() == me' in f16 and 'delete_temp("chin/pen_rolled")' in f16
    f14 = room_src('F14')
    assert 'delete_temp("chin/pen_rolled")' in f14 and 'query(string prop' not in f14
    assert exits('F14')['north'] == 'f12' and exits('F12')['south'] == 'f14'
    assert 'inherit HOCKSHOP;' in room_src('L44') and 'set("no_fight", 1);' in room_src('L44')
    assert '"jump"' in room_src('H12') and '__DIR__"j12"' in room_src('H12')
    assert '"enter"' in room_src('Z14') and '"immerse"' in room_src('Z12')
    assert '"whistle"' in room_src('R14') and '"touch"' in room_src('J48')
    assert '(enter)' in room_src('Z14') and '(immerse)' in room_src('Z12')
    assert 'extra_room_desc' in room_src('N36') and 'extra_room_desc' in room_src('L42')


def test_npc_placement():
    placed = {
        'J24': {'yen_hong', 'senkun_tez'}, 'L28': {'yu_wen'}, 'T26': {'taoist_master', 'sonchin_taoist'}, 'T28': {'island_master', 'huge_monkey'},
        'P42': {'jen_commando'}, 'P46': {'jia_qiu_yu', 'hsu_xiao_er'}, 'V46': {'liu_shang_min'}, 'V48': {'chin_chao_tian'},
    }
    for room, names in placed.items():
        found = set(re.findall(r'"/d/chin/npc/([a-z_]+)" : \d+', room_src(room)))
        assert found == names, room
        for n in names:
            assert (C / 'npc' / (n + '.c')).exists(), n
    assert '"/d/npc/swordman" : 4' in room_src('N34')
    # 上山小路的武官改用通用武官（使用者指示，2026-12-17）
    assert '"/d/npc/lieutenant" : 2' in room_src('P42')
    assert (MUD / 'd' / 'npc' / 'lieutenant.c').exists()
    assert (MUD / 'd' / 'npc' / 'swordman.c').exists()
    assert '"/d/chin/npc/liuye_the_master_of_grimace" : 1' in room_src('N22')
    assert '"/d/chin/npc/taoist_leader" : 1' in room_src('F24')
    assert 'patrol' not in read(C / 'npc' / 'liuye_the_master_of_grimace.c').lower().replace('legacy_npc', '')
    assert not (MUD / 'd/graveyard/npc/liuye_the_master_of_grimace.c').exists() and not (MUD / 'd/taiyi/npc/taoist_leader.c').exists()
    assert '"/d/chin/obj/sunwolf_herb" : 1' in room_src('V14') and '"/d/chin/obj/bamboo" : 1' in room_src('P44')
    herb = read(C / 'obj' / 'sunwolf_herb.c')
    assert 'consume_stat("food", 200)' in herb and 'consume_stat("water", me->query_stat("water"))' in herb
    assert '#define BAMBOO_VOLUME 200000' in read(C / 'obj' / 'bamboo.c')
    moved = read(MUD / 'adm' / 'etc' / 'moved_paths')
    for n in ('yen_hong', 'lieutenant', 'liu_shang_min'):
        assert f'/custom/legacy_npc/{n} /d/chin/npc/{n}' in moved
    assert '/d/swaylan/npc/swordman /d/npc/swordman' in moved


def test_maze():
    # 正確方向走到下一間，其他出口回橫骨房；橫骨房的 south 回傳武廳；第八間沒有正確出口。
    for i, f in enumerate(MAZE):
        ex = exits(f)
        for d, t in ex.items():
            if d == MAZE_OK[i]:
                assert t == MAZE[i + 1], (f, d)
            elif (f, d) == ('f12', 'south'):
                assert t == 'f14'
            else:
                assert t == 'f12', (f, d, t)
        s = room_src(f)
        assert 'set("map/layer", "地下");' in s and 'valid_leave' in s and '__DIR__"npc/' in s
    assert sorted(exits('maze8')) == ['north', 'northwest', 'west']
    assert '老僧  二念' in room_src('maze3')
    for f, n in (('f12', 'chen_saou_yi'), ('maze2', 'ton_ro_han'), ('maze3', 'eaname_old_bonze'), ('maze4', 'wang_gi'),
                 ('maze5', 'beili_chi_han'), ('maze5', 'duck'), ('maze6', 'secret_taoist'), ('maze7', 'fire_elephant'),
                 ('maze8', 'feng_qi_yu')):
        assert f'__DIR__"npc/{n}"' in room_src(f) and (C / 'npc' / (n + '.c')).exists(), n
    assert 'carry_object' not in read(C / 'npc' / 'chen_saou_yi.c')   # 褰邵衣空身（使用者，2026-12-10）


def test_new_npcs_2026_12_10():
    want = {'J12': 'fool_girl', 'H14': 'herb_child', 'F16': 'tiny_mouse', 'T22': 'mowen_cook', 'F24': 'taiyi_taoist',
            'T24': 'blindman', 'T26': 'sonchin_taoist', 'T28': 'huge_monkey', 'N32': 'pan_chao', 'N36': 'black_guard',
            'N40': 'red_guard', 'L44': 'old_woman', 'V44': 'liu_kai_zhi', 'N48': 'ro_sen_chao', 'F42': 'yu_shao_me',
            'F34': 'nightmare_tiger', 'H32': 'wild_horse', 'D38': 'marmot', 'J40': 'golden_rat'}
    for room, n in want.items():
        assert f'"/d/chin/npc/{n}" :' in room_src(room), (room, n)
    assert '"/d/chin/npc/chin_guard" : 4' in room_src('N40')
    for room, c in (('N38', 3), ('P32', 2), ('R26', 2), ('L42', 5)):
        assert f'"/d/chin/npc/blade_guard" : {c}' in room_src(room), room
    assert '/custom/legacy_npc/yu_shao_me /d/chin/npc/yu_shao_me' in read(MUD / 'adm' / 'etc' / 'moved_paths')
    assert (C / 'npc' / 'old_ox.c').exists() and (C / 'npc' / 'ghost_toad.c').exists()
    assert 'ox_tendon' in read(C / 'npc' / 'old_ox.c') and 'poison_frog_meat' in read(C / 'npc' / 'ghost_toad.c')
    pan = read(C / 'npc' / 'pan_chao.c')
    for item, n in (('/custom/item/ancient_bag', 20), ('/d/chin/npc/obj/ointment', 50), ('/custom/weapon/blade/blue_poison_blade', 2),
                    ('/d/chin/npc/obj/gone_pill', 30), ('/custom/item/super_skin', 2), ('/d/chin/npc/obj/clear_potion', 10), ('/obj/dust', 5)):
        assert f'"{item}" : {n},' in pan, item
    assert 'set("value", 500000);' in read(MUD / 'custom/weapon/blade/blue_poison_blade.c')
    o = read(C / 'npc' / 'obj' / 'ointment.c')
    assert 'add_action("do_blott", "blott");' in o and '(blott)' in o and 'start_busy(1);' in o and 'set("value", 5000);' in o
    # 可以幫同房間的人貼（blott <id>），藥效看貼的人的神農之術
    assert 'present(arg, environment(me))' in o and 'target->supplement_stat("kee"' in o and '貼在$n身上' in o
    g = read(C / 'npc' / 'obj' / 'gone_pill.c')
    assert 'heal_stat("gin", 30)' in g and 'heal_stat("kee", 50)' in g and 'supplement_stat("food", 5)' in g and 'consume_stat("water", 30)' in g
    p = read(C / 'npc' / 'obj' / 'clear_potion.c')
    assert 'set("base_value", 320);' in p and 'set_volume(SIP_VOLUME * 10);' in p and 'supplement_stat("water", 10)' in p
    assert '你體內的毒性已盡數化去。' in p
    k = read(C / 'npc' / 'liu_kai_zhi.c')
    assert 'command("say 是誰！大膽！");' in k and '"/d/chin/v46"' in k and 'is_fighting()' in k


def test_taoist_master_stats():
    t = read(C / 'npc' / 'taoist_master.c')
    assert 'set_attr("wis", 45);' in t and 'set_attr("con", 50);' in t
    assert all(f'set_stat_maximum("{k}", {v});' in t for k, v in (('gin', 1200), ('kee', 1200), ('sen', 1800)))


def test_saffron():
    assert '"/d/chin/obj/saffron" : 2' in room_src('J14')
    f = read(C / 'obj' / 'saffron.c')
    assert 'set_name("藏紅花", ({ "saffron", "flower" }));' in f and 'set("base_value", 2000);' in f and 'inherit COMBINED_ITEM;' in f
    assert 'supplement_stat("food", 20)' in f and f.count('10 + random(6)') == 3


def test_blade_man():
    assert '"/d/chin/npc/blade_man" : 1' in room_src('L30')
    b = read(C / 'npc' / 'blade_man.c')
    assert 'set_name("刀客", ({ "blade man", "man" }));' in b
    assert 'carry_object("/obj/area/obj/blade")->wield();' in b and 'carry_object("/obj/area/obj/cloth")->wear();' in b


def test_swordman_equipment():
    s = read(MUD / 'd' / 'npc' / 'swordman.c')
    assert '/obj/area/obj/longsword")->wield();' in s
    assert '/obj/area/obj/shortsword")->wield("secondhand sword");' in s
    assert '/obj/area/obj/cloth")->wear();' in s


def test_web_map():
    g = json.loads(read(ROOT / 'web/world_static_map.json'))
    n = {x['id']: x for x in g['nodes'] if x['id'].startswith('/d/chin/')}
    assert len(n) == 92 + 7
    assert {(n['/d/chin/' + f]['x'], n['/d/chin/' + f]['y']) for f in MAZE} == {(n['/d/chin/f12']['x'], n['/d/chin/f12']['y'])}
    assert all(x['area'] == '青邪宮' for x in n.values())
    assert n['/d/chin/h24']['layer'] == '二樓' and n['/d/chin/f16']['layer'] == '地下' and n['/d/chin/j12']['layer'] == '井底'
    assert n['/d/chin/n40']['x'] == n['/d/chin/n38']['x'] and n['/d/chin/n40']['y'] == n['/d/chin/n38']['y'] + 1
    ids = {x['id'] for x in g['nodes']}
    for e in g['edges']:
        if e['from'].startswith('/d/chin/'):
            assert e['to'] in ids, e


def test_kaizhi_letter_quest():
    # 劉愾之的信任務串（使用者，2026-12-14）：打倒秦朝天拿板斧 → 交給劉尚民放行 → 劉愾之寫信。
    axe = read(C / 'npc' / 'obj' / 'broadaxe.c')
    assert 'set_name("染血的板斧"' in axe and 'roll_affix' not in axe and 'setup_axe(2, 11, 100, 0);' in axe
    chin = read(C / 'npc' / 'chin_chao_tian.c')
    assert '#define AXE        "/obj/area/obj/broadaxe"' in chin and 'carry_object(AXE)->wield();' in chin
    assert 'killer->query_temp(ASKED)' in chin and 'new(BLOODY_AXE)' in chin and '的身上取出沾血的板斧。' in chin
    assert 'random(4)' in chin and 'set("attitude"' not in chin and '#define SHOUT 6' in chin and '"military service": 150' in chin
    for line in ('別再躲著了！快出來！', '別以為躲在車子中就沒事，我的人很快就到了。', '就你們兩個手無縛雞之力的人，別再躲了。'):
        assert line in chin
    min_ = read(C / 'npc' / 'liu_shang_min.c')
    assert 'set("age", 20);' in min_ and 'string block(object me)' in min_
    assert 'guard->block(me)' in room_src('V46')
    assert 'rank("respectful")' in min_ and 'set_temp(PASS, 1)' in min_ and 'destruct(ob)' in min_
    assert 'me->set_temp(ASKED, 1);' in min_ and 'kaizhi_axe' not in min_
    assert '父親大人正在休息，請' in min_ and '真有要事要找父親，先去把前面的無賴幫忙打發走。' in min_
    k = read(C / 'npc' / 'liu_kai_zhi.c')
    assert 'set("age", 50);' in k and '中年人' in k and '年輕人' not in k
    assert 'carry_object("/d/chin/npc/obj/letter")' not in k and 'new(LETTER)' in k and 'delete_temp(PASS)' in k
    assert '這無恥小人已叫囂多日。' in k and '才丐兄與吾乃結拜兄弟' in k
