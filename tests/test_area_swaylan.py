from pathlib import Path
from placement import current
import json
import re
import unicodedata

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
S = MUD / 'd' / 'swaylan'
L = S / 'lunmay'
TEMPLE = S / 'temple'
BUXUAN = S / 'buxuan'
FOREST = S / 'forest'
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east', 'northeast': 'southwest',
       'southwest': 'northeast', 'northwest': 'southeast', 'southeast': 'northwest', 'up': 'down', 'down': 'up',
       'enter': 'out', 'out': 'enter'}
# 舊資料全文引用的房間不受長度限制。
LEGACY = {'/d/swaylan/' + r for r in ('inn', 'inn2', 'north_street2', 'pawnshop', 'lunmay/front_yard',
                                       'lunmay/hall', 'temple/gate', 'buxuan/hut', 'buxuan/residence',
                                       'forest/chamber')}
# 用指令進去、出口出來的單向出口（沐華居 out 回石階；進去要 enter 大廳）。
ONE_WAY = {('/d/swaylan/forest/entrance', 'out'),
           ('/d/swaylan/forest/clearing', 'up'), ('/d/swaylan/forest/chamber', 'out')}


def all_rooms():
    return sorted(S.glob('*.c')) + sorted(L.glob('*.c')) + sorted(TEMPLE.glob('*.c')) + sorted(BUXUAN.glob('*.c')) + sorted(FOREST.glob('*.c'))


def rid(p):
    return '/' + p.relative_to(MUD).with_suffix('').as_posix()


def read(p):
    return current(p).read_text(encoding='utf-8')   # 搬走的檔案照 adm/etc/moved_paths 找（docs/NPC_ITEM_PLACEMENT.md）


def exits(room_id):
    # 傳回 {方向: 目的地房間代號}，__DIR__ 換成絕對路徑。
    p = MUD / (room_id.lstrip('/') + '.c')
    m = re.search(r'set\("exits", \(\[(.*?)\]\)\);', read(p), re.S)
    if not m:
        return {}
    base = room_id.rsplit('/', 1)[0] + '/'
    return {d: (t if rel == '' else base + t)
            for d, rel, t in re.findall(r'"([a-z]+)" : (__DIR__)?"([^"]+)"', m.group(1))}


def long_text(p):
    return re.search(r'@LONG\n(.*?)\nLONG', read(p), re.S).group(1)


def test_rooms_and_npcs():
    assert len(list(S.glob('*.c'))) == 37
    assert len(list(L.glob('*.c'))) == 12
    assert len(list(TEMPLE.glob('*.c'))) == 5
    assert len(list(BUXUAN.glob('*.c'))) == 14
    assert len(list(FOREST.glob('*.c'))) == 9
    for p in all_rooms():
        s = read(p)
        # 水嵐這邊只有冷梅莊、密林是獨立區域，其他都算水嵐縣（使用者指示，2026-10-30）。
        area = {L: '冷梅莊', FOREST: '密林'}.get(p.parent, '水嵐縣')
        assert re.search(r'set\("map/area", "' + area + r'"\);', s), p.stem
        for npc in re.findall(r'__DIR__"npc/([a-z_0-9]+)"', s):
            assert (p.parent / 'npc' / (npc + '.c')).exists(), (p.stem, npc)
        for f in re.findall(r'"(/[a-z_/0-9]+)" : \d', s):
            assert (MUD / (f.lstrip('/') + '.c')).exists(), (p.stem, f)


def test_exits_are_two_way():
    for p in all_rooms():
        for d, t in exits(rid(p)).items():
            if (rid(p), d) in ONE_WAY:
                continue
            assert exits(t).get(OPP[d]) == rid(p), (rid(p), d, t)


NO_LINE_START = '﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…'


def wrapped_widths(text, width=70, first=4):
    # 照 adm/simul_efun/utf8.c 的 cjk_wrap()：收尾標點不放行首，會掛在上一行尾端。
    widths = [first]
    for ch in text:
        w = 2 if unicodedata.east_asian_width(ch) in 'WF' else 1
        if widths[-1] + w > width and ch not in NO_LINE_START:
            widths.append(0)
        widths[-1] += w
    return widths


def test_description_length():
    # 自寫敘述三～四行：首行空四格、每行 70 寬（中文算 2），最後一行至少六個字；
    # 標點不可剛好掛在行尾凸出去（使用者指示，2026-10-30）。
    # 舊資料不受行數限制，但同樣要對齊（使用者指示：對齊為主，可微調舊文）。
    for p in all_rooms():
        widths = wrapped_widths(long_text(p))
        assert max(widths) <= 70, (p.stem, widths)
        if rid(p) not in LEGACY:
            assert len(widths) in (3, 4) and widths[-1] >= 12, (p.stem, widths)


def test_no_command_hints():
    hint = re.compile(r'[（(][^（）()\n]{1,14}[）)]|[a-z]{3,}')
    for p in all_rooms():
        assert not hint.search(long_text(p)), p.stem


def test_special_rooms():
    assert 'inherit INN;' in read(S / 'inn.c')
    assert 'inherit BANK;' in read(S / 'bank.c')
    assert 'inherit HOCKSHOP;' in read(S / 'pawnshop.c')
    s = read(S / 'chien_store.c')   # 錢記商號不是銀行，是藥鋪（使用者指示，2026-10-30）
    assert 'inherit HERB;' in s and 'replace_program' not in s
    assert 'set("map/layer", "二樓");' in read(S / 'inn2.c')
    assert '__DIR__"npc/pawn_guard" : 2,' in read(S / 'pawnshop.c')   # 守衛兩名（使用者指示，2026-10-30）
    for r in ('ferry', 'bank', 'inn2', 'pawnshop'):
        assert 'set("no_fight", 1);' in read(S / (r + '.c')), r
    s = read(S / 'north_gate.c')
    assert 'arg != "破洞"' in s and 'move("/d/swaylan/old_ferry")' in s
    assert '"/d/swaylan/npc/huang_tien_ba" : 1' in read(S / 'escort_hall.c')
    assert '"/d/swaylan/npc/kao_fon" : 1' in read(S / 'escort_side.c')


def test_shops():
    for npc in ('waiter', 'richman', 'smith'):
        s = read(S / 'npc' / (npc + '.c'))
        for f in re.findall(r'"(/[a-z_/]+)" : \d+', s):
            assert (MUD / (f.lstrip('/') + '.c')).exists(), (npc, f)
    assert '"/obj/alchemist/heat_firewood" : 10000' in read(S / 'npc/richman.c')
    assert 'SKIN_CAPACITY 3000' in read(S / 'obj/chrysanthemum_skin.c')
    assert 'BOTTLE_CAPACITY 1000' in read(S / 'obj/white_wine.c')


def test_web_map():
    g = json.loads(read(ROOT / 'web/world_static_map.json'))
    ids = {n['id'] for n in g['nodes'] if n['id'].startswith('/d/swaylan/')}
    assert ids == {rid(p) for p in all_rooms()}


def test_lunmay_manor():
    # 梅影風搬回冷梅莊正廳、不走動、不再傳授冷梅劍法（使用者指示，2026-10-30）。
    assert '"/d/swaylan/lunmay/npc/may_yin_fong" : 1,' in read(L / 'hall.c')
    assert 'may_yin_fong' not in read(MUD / 'd/wutang/crossroad.c')
    s = read(MUD / 'd/swaylan/lunmay/npc/may_yin_fong.c')
    assert 'wander' not in s
    assert '冷梅劍法的要訣需要自行體會，到前院去練習，等你能夠一劍七環時就算有所小成了。' in s
    assert '"north" : __DIR__"lunmay/gate",' in read(S / 'crossroad.c')
    for r in ('side_hall', 'bedroom', 'corridor_w', 'corridor_e'):
        assert 'create_door(' in read(L / (r + '.c')), r
    # 前院穿環：冷梅莊弟子、手上有劍、已會就不用練；耗精 10、忙碌 1；36 次學成。
    s = read(L / 'front_yard.c')
    for part in ('add_action("do_practice", "practice");', 'arg != "lunmay"',
                 '"fighter.lunmay"', 'query_temp("weapon/sword")',
                 '已經練成冷梅劍法，不用再在這裡練習了。', 'gender_self(me)',
                 '"環" : "在前院的橫樑中，懸掛著七個空心的鐵環，讓弟子可以練習 (practice lunmay) 冷梅劍法。"',
                 '#define RINGS_DONE  36', '#define GIN_COST    10', 'me->start_busy(1);',
                 'rings = 1 + to_int(sqrt(to_float(count)));', 'apply_gain_progression'):
        assert part in s, part
    # tell_room 的排除對象照其他程式的慣例寫成陣列 ({ me })。
    assert ', me);' not in s and s.count('({ me }));') == 2


def test_temple_and_buxuan():
    # 東大街往北接寶蓮寺、山坡地往東南接落雲峰的山坡。
    assert '"north" : __DIR__"temple/gate",' in read(S / 'east_street3.c')
    assert '"southeast" : __DIR__"buxuan/slope",' in read(S / 'hillside.c')
    for r in ('gate', 'main_hall'):
        assert 'set("no_fight", 1);' in read(TEMPLE / (r + '.c')), r
    # 經書照寶蓮寺售價五兩銀子（使用者指示，2026-10-30）。
    for b in ('almsdeed_story', 'mercy', 'afterlife', 'buddha'):
        assert 'set("value", 500);' in read(MUD / 'obj/books' / ('book_of_' + b + '.c')), b
        assert '/obj/books/book_of_' + b in read(TEMPLE / 'npc/abbot.c'), b
    s = read(TEMPLE / 'npc/young_nun.c')
    assert '#define AREA_PREFIX     "/d/swaylan/temple/"' in s
    # 爬山壁：基本閃躲 60 或機敏 25；上面用 climb 峭壁下來；石階 enter 大廳進沐華居。
    s = read(BUXUAN / 'cliff.c')
    assert 'arg != "山壁"' in s and 'query_skill("dodge", 1) < 60' in s and 'query_attr("dex") < 25' in s
    s = read(BUXUAN / 'cliff_top.c')
    assert 'arg != "峭壁"' in s and '"山壁" : "在山壁上有許多的刻痕' in s
    assert 'arg != "大廳"' in read(BUXUAN / 'steps2.c')
    assert '"enter" : __DIR__"residence",' in read(BUXUAN / 'steps2.c')
    # 駱雲峰傳授雲峰筆招。
    s = read(BUXUAN / 'npc/ro_yun_feng.c')
    assert 'set_skill("uenfon", 80);' in s and 'SKILL_D("uenfon")->valid_learn(me)' in s
    assert (MUD / 'daemon/skill/uenfon.c').exists()
    assert '"/d/swaylan/buxuan/npc/ro_yi" : 1,' in read(BUXUAN / 'residence.c')


def test_forest():
    # 密林邊緣 enter 密林；石碑 push 掉進空地、空地 up 回石碑（2026-11-01）；大廳 kick 石頭進密室、密室 out 回來。
    assert 'arg != "密林"' in read(S / 'forest_edge.c') and 'forest/entrance' in read(S / 'forest_edge.c')
    s = read(FOREST / 'stele.c')
    assert 'arg != "石碑"' in s and 'move("/d/swaylan/forest/clearing")' in s
    assert 'south' not in exits('/d/swaylan/forest/stele')
    assert exits('/d/swaylan/forest/clearing')['up'] == '/d/swaylan/forest/stele'
    assert exits('/d/swaylan/forest/clearing')['south'] == '/d/swaylan/forest/tunnel'
    assert exits('/d/swaylan/forest/tunnel')['north'] == '/d/swaylan/forest/clearing'
    s = read(FOREST / 'hideout.c')
    assert 'arg != "石頭"' in s and 'move("/d/swaylan/forest/chamber")' in s
    # 戰場功勳（改由土匪檔依等級計算，使用者指示，2026-12-17）與隨機 5～30 兩。
    for npc in ('bandit', 'bandit_leader', 'bandit_chief', 'bandit_captain', 'bandit_general'):
        s = read(FOREST / 'npc' / (npc + '.c'))
        assert 'inherit F_BANDIT;' in s and '"military service"' not in s, npc
        assert 'carry_money("silver", 5 + random(26));' in s, npc
        for f in re.findall(r'carry_object\("(/[a-z_/]+)"\)', s):
            assert (MUD / (f.lstrip('/') + '.c')).exists(), (npc, f)
    # 土匪檔預設主動攻擊；大統領、賊帥不主動攻擊（使用者指示，2026-12-17）。
    for npc in ('bandit', 'bandit_leader', 'bandit_chief'):
        assert 'set("attitude", "peaceful");' not in read(FOREST / 'npc' / (npc + '.c')), npc
    for npc in ('bandit_captain', 'bandit_general'):
        assert 'set("attitude", "peaceful");' in read(FOREST / 'npc' / (npc + '.c')), npc
    assert '右眼卻罩著一只黑皮眼罩' in read(FOREST / 'npc/bandit_general.c')
    assert 'bi_jade_armor' in read(FOREST / 'npc/bandit_chief.c')
    assert 'wolf_armor' not in read(FOREST / 'npc/bandit_captain.c')
    # 原資料物品改成設計表數值、敘述不變（使用者指示，2026-10-30）。
    s = read(MUD / 'd/swaylan/forest/npc/obj/needle_sword.c')
    assert 'set_weight(7500);' in s and 'init_damage(3, 15, 150, 3, "sword");' in s and 'void miss_ob' in s
    assert 'random(100) >= 50' in s and 'consume_stat("kee", 10, me)' in s
    s = read(MUD / 'd/swaylan/forest/npc/obj/dragon_tiger_axe.c')
    assert 'set_weight(10000);' in s and 'set("value", 30000);' in s and '"damage": 10,' in s
    s = read(MUD / 'd/swaylan/forest/npc/obj/dragon_jade_robe.c')
    assert '"defense": 10,' in s and '"armor_vs_fire": 10,' in s and '"armor_vs_ice": 20,' in s
    s = read(FOREST / 'obj/bi_jade_armor.c')
    assert '"armor": 15,' in s and '"con": 1,' in s and '"wis": 1,' in s


if __name__ == '__main__':
    for name, fn in list(globals().items()):
        if name.startswith('test_') and callable(fn):
            fn()
    print('ok')
