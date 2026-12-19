from pathlib import Path

# 幫派信物與幫派專屬房間（docs/CLAN_HALL.md，使用者指示 2026-12-06）。
ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'


def read(p):
    return (MUD / p).read_text(encoding='utf-8')


def test_design_doc_exists():
    assert (ROOT / 'docs' / 'CLAN_HALL.md').exists()


def test_clanset_is_arch_only():
    s = read('cmds/arch/clanset.c')
    assert 'SECURED_ARCH_COMMAND;' in s
    assert 'name == "none"' in s
    assert 'ensure_offline_symbol' in s and 'CLAN_D->set_pending(id, name);' in s
    # 存檔不能有空行
    assert '(: $1 != "" :)' in s


def test_daemon_only_trusts_clanset():
    s = read('daemon/misc/clan_d.c')
    assert '#define CLANSET_CMD  "/cmds/arch/clanset"' in s
    for fn in ('int register_clan', 'int set_pending', 'int grant'):
        body = s[s.index(fn):]
        body = body[:body.index('\n}\n')]
        assert '!from_clanset()' in body, fn
    assert '#define ENTRANCE     "/d/snow/post_office"' in s
    assert '#define LEFT_ROOM    "/d/snow/square_w"' in s
    assert '便不知去向' not in s   # 離開時原地的人看不到敘述（使用者指示，2026-12-14）
    assert 'rs["gate"]->set("exits/out", "/d/snow/square");' in s


ROOMS = {
    'gate': ('幫派大門', 'ROOM'), 'hall': ('幫派大廳', 'ROOM'), 'treasure': ('珍寶閣', 'ROOM'),
    'vault': ('庫房內', 'ROOM'), 'arena_w': ('西演武場', 'ROOM'), 'arena_e': ('東演武場', 'ROOM'),
    'stake_w': ('西木樁林', 'ROOM'), 'stake_e': ('東木樁林', 'ROOM'), 'herb_n': ('北靈丹閣', 'HERB'),
    'herb_s': ('南靈丹閣', 'HERB'), 'train_n': ('北練功房', 'ROOM'), 'train_s': ('南練功房', 'ROOM'),
}


def test_twelve_room_templates():
    # 2026-12-07 改版：十二間，放 /d/clan；只有大廳禁止戰鬥、可存成起點。
    d = read('daemon/misc/clan_d.c')
    for k, (short, base) in ROOMS.items():
        s = read('d/clan/%s.c' % k)
        assert 'inherit %s;' % base in s, k
        assert 'set("short", "%s");' % short in s, k
        assert '#include "/d/clan/clan_room.h"' in s, k
        assert 'set("no_recall", 1);' in s and 'no_magic' not in s, k
        assert ('set("no_fight", 1);' in s) == (k == 'hall'), k
        assert ('set("valid_startroom", 1);' in s) == (k == 'hall'), k
        assert 'set("exits"' not in s and 'replace_program' not in s, k
        assert 'checkin' not in s.split('LONG')[1], k
        assert '"/d/clan/%s"' % k in d, k
    h = read('d/clan/clan_room.h')
    assert 'int receive_object' in h and 'query("clan_name")' in h


def test_entrance_hidden():
    # 入口 2026-12-14 從雪亭鎮廣場西邊搬到雪亭驛（使用者指示）。
    s = read('d/snow/post_office.c')
    assert 'replace_program' not in s
    assert 'wizardp(me) && !present("clan mark", me)' in s
    assert 'checkin' not in s.split('LONG')[1]
    assert 'checkin' not in read('d/snow/square_w.c')


def test_symbol():
    s = read('obj/clan_mark.c')
    assert 'add_action("do_checkin", "checkin");' in s
    assert 'CLAN_D->watch_revive(environment());' in s
    assert 'CLAN_D->settle(environment())' in s


def test_accept_and_establish_closed_but_kept():
    s = read('cmds/std/ccmd.c')
    assert '#define ACCEPT_OPEN 0' in s and 'if( !ACCEPT_OPEN )' in s
    assert 'who->set("clan/clan_level", 1);' in s     # 原本的收人程式還在
    s = read('cmds/std/cestablish.c')
    assert '#define ESTABLISH_OPEN 0' in s and 'if( !ESTABLISH_OPEN )' in s
    assert 'input_to("get_clan_name", me);' in s


def test_hall_pot_and_restock():
    assert '"/d/snow/obj/pot" : 1' in read('d/clan/hall.c')
    h = read('d/clan/clan_room.h')
    assert 'this_object()->restock();' in h


def test_store_goods():
    s = read('d/clan/treasure.c')
    assert 'heat_firewood' not in s      # 2026-12-07 松柴不賣了
    for f, n in (('/custom/item/scroll/blank', 3000), ('/custom/item/scroll/yin', 1000),
                 ('/custom/item/scroll/yang', 1000), ('/custom/item/scroll/nature', 1000),
                 ('/obj/alchemist/heat_furnace', 20), ('/obj/food/manto', 50),
                 ('/obj/alchemist/heat_reactor', 100), ('/custom/item/ancient_bag_plus', 5),
                 ('/d/npc/obj/waterskin', 5)):
        assert '"%s",' % f in s and ' %d }' % n in s, f
        assert (MUD / (f.lstrip('/') + '.c')).exists(), f
    assert 'add_action("do_list", "list");' in s and 'add_action("do_buy", "buy");' in s
    assert 'idx = matches[pick - 1];' in s     # buy scroll 2 = 第二種 scroll


def test_layout_and_npcs():
    d = read('daemon/misc/clan_d.c')
    assert '({ "treasure", "enter", "vault"    })' in d and '({ "vault",    "out",   "treasure" })' in d
    assert 'query_room(name, "gate")' in d
    for room, npc, n in (('gate', 'clan_guard', 2), ('treasure', 'treasure_guard', 2),
                         ('arena_w', 'guest_leader', 4), ('arena_e', 'guest_leader', 4),
                         ('stake_w', 'combat_stake', 2), ('stake_e', 'combat_stake', 2)):
        assert '"/d/clan/npc/%s" : %d' % (npc, n) in read('d/clan/%s.c' % room), room
    g = read('d/clan/npc/guard.h')
    assert 'int accept_fight(object ob) { return 1; }' in g and 'void lose_fight' in g
    l = read('d/clan/npc/guest_leader.c')
    assert 'set_class("soldier");' in l and 'carry_object' not in l
    assert 'set("chat_chance_combat", 50);' in l
    assert 'inherit "/feature/npc/dummy";' in read('d/clan/npc/combat_stake.c')
    b = read('d/clan/obj/storage_box.c')
    assert 'set_max_encumbrance(4500000);' in b and 'water' not in b
    g = read('d/clan/gate.c')
    assert 'set("fishing", 1);' in g and '(fish)' in g and '池塘' in g.split('LONG')[1]
    assert '"/d/clan/obj/storage_box" : 1' in read('d/clan/vault.c')


def test_training_room():
    t = read('d/clan/train_room.h')
    assert '#define TRAIN_TICK      20' in t and '#define TRAIN_FATIGUE   5' in t
    assert 'query_stat_maximum(st) * 5 / 100' in t and '#define TRAIN_MIN       30' in t
    for k in ('train_n', 'train_s'):
        assert '#include "/d/clan/train_room.h"' in read('d/clan/%s.c' % k)


def test_recall_blocked_both_ways():
    s = read('daemon/skill/mao-shan_mysticism.c')
    assert 'environment(me)->query("no_recall")' in s
    assert 'room->query("no_magic") || room->query("no_recall")' in s


def test_daemon_reload_keeps_rooms():
    s = read('daemon/misc/clan_d.c')
    assert 'adopt_rooms();' in s and 'children(file)' in s
    body = s[s.index('void adopt_rooms()\n{'):]
    body = body[:body.index('\n}\n')]
    # 範本被清掉時也要認得回複本（2026-12-09）
    assert 'find_object(' not in body
    assert 'if( m < n ) continue;' in body
    assert 'rs[key]->set("clan_room_key", key);' in s


def test_reconnect_to_template_redirects():
    # 斷線重連只記得範本檔名，範本要把人送回自己幫派的複本，不然會卡在最後樂園。
    h = read('d/clan/clan_room.h')
    # 範本不能擋人：存成起點的人上線時進不了，會被直接請下線。
    assert '!clonep()' in h and 'send_to_copy(me);' in h
    assert 'ob->move("/d/snow/square_w")' in h
    assert 'query_room_by_file(clan, base_name(this_object()))' in h
    # 舊版雪亭鎮的幫派房間檔案已刪除；存在舊大廳的起點由信物載入時改到新大廳。
    for f in ('clan_hall.c', 'clan_herb.c', 'clan_store.c', 'clan_arena.c', 'clan_room.h'):
        assert not (MUD / 'd' / 'snow' / f).exists(), f
    d = read('daemon/misc/clan_d.c')
    assert 'fix_startroom(owner);' in d and '#define NEW_HALL      "/d/clan/hall"' in d


def test_hall_startroom_and_board():
    hall = read('d/clan/hall.c')
    assert 'set("valid_startroom", 1);' in hall and 'inherit INN' not in hall
    b = read('daemon/board/clan_board.c')
    assert 'inherit BULLETIN_BOARD;' in b and '"幫派佈告欄"' in b and 'set("capacity", 50);' in b
    d = read('daemon/misc/clan_d.c')
    assert '"clan_" + (idx + 1)' in d and 'hang_board(name, rs["hall"]);' in d


def test_clanset_create_list_dissolve():
    # 2026-12-09：名稱打錯不再自動建幫；-c 設立、-l 列出、-d 解散（先確認）。
    s = read('cmds/arch/clanset.c')
    main = s[s.index('int main('):]
    main = main[:main.index('\n}\n')]
    assert main.count('CLAN_D->register_clan(name);') == 1
    assert 'sscanf(arg, "-c %s", name)' in main
    assert 'sscanf(arg, "-d %s", name)' in main and 'input_to("confirm_dissolve", me, name);' in main
    assert 'arg == "-l"' in main
    assert 'name != "none" && !CLAN_D->is_clan(name)' in main
    assert 'CLAN_D->dissolve_clan(name)' in s


def test_dissolve_keeps_board_numbers():
    s = read('daemon/misc/clan_d.c')
    body = s[s.index('int dissolve_clan'):]
    body = body[:body.index('\n}\n')]
    assert '!from_clanset()' in body
    # 位置換成 0，不往前補，其他幫派的佈告欄序號不變
    assert 'clans[idx] = 0;' in body and 'clans -= ' not in body
    assert 'destruct(room);' in body
    assert body.index('destruct(room);') < body.index('rm(DATA_DIR + "board/clan_"')
    assert 'users()' in body
    assert 'string *query_clans() { return filter(clans, (: stringp :)); }' in s
    assert 'implode(clans' not in s
    # 解散的幫派不再產生房間；離線幫眾上線時除籍
    q = s[s.index('object query_room('):]
    assert 'if( is_dissolved(name) ) return 0;' in q[:q.index('\n}\n')]
    st = s[s.index('int settle('):]
    assert 'dissolve_member(owner, name, 1);' in st[:st.index('\n}\n')]


def test_revive_reissue_waits_until_awake():
    # 還陽後會昏迷，昏迷時負重上限是 0，信物放不進身上；要等醒來才補（使用者指示，2026-12-09）。
    s = read('daemon/misc/clan_d.c')
    assert 'int ensure_symbol(object owner)' in s
    body = s[s.index('void check_revive()'):]
    body = body[:body.index('\n}\n')]
    assert '!living(ob)' in body and 'ensure_symbol(ob);' in body
    for p in ('d/wutang/npc/town_god.c', 'std/room/temple.c'):
        t = read(p)
        # 昏倒之前就補，人昏倒時身上已經有信物（使用者指示，2026-12-09）
        assert t.index('"/daemon/misc/clan_d"->ensure_symbol(') < t.index('make_living_faint'), p


def test_clan_mark_is_plain_item():
    # 幫派信物改成單純的物品「XXX身分令牌(clan mark)」，檔名 clan_mark（使用者指示，2026-12-14）。
    assert not (MUD / 'obj' / 'clan_symbol.c').exists()
    s = read('obj/clan_mark.c')
    assert 'inherit ITEM;' in s and 'F_FINGER_EQ' not in s and 'wear_as' not in s
    assert '"身分令牌", ({"clan mark", "mark"})' in s
    assert '這是一個幫派身分的證明。' in s and 'checkin	可在雪亭驛使用﹐進入幫派大門' in s
    assert '/obj/clan_symbol /obj/clan_mark' in read('adm/etc/moved_paths')
    for p in ('daemon/misc/clan_d.c', 'cmds/arch/clanset.c', 'cmds/std/ccmd.c',
              'cmds/std/cestablish.c', 'd/snow/post_office.c'):
        t = read(p)
        assert 'clan symbol' not in t and '"/obj/clan_symbol"' not in t, p


def test_clan_nick_width_matches_web():
    # 暱稱照網頁版字型的寬度計算，網頁上寬窄不一的符號不收，窄的波浪號換成全形「～」（2026-12-19）。
    d = read('daemon/misc/clan_d.c')
    for fn in ('int nick_char_width(string ch)', 'string clean_nick(string nick)', 'int nick_width(string nick)'):
        assert fn in d
    assert 'ch = "～"' in d
    mark = read('obj/clan_mark.c')
    assert 'CLAN_D->clean_nick(ob->query("clan/nick"))' in mark
    assert 'CLAN_D->nick_width(nick)' in mark
    ccmd = read('cmds/std/ccmd.c')
    assert 'CLAN_D->clean_nick(target)' in ccmd
