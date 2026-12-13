from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'


def read(p):
    return (MUD / p).read_text(encoding='utf-8')


def test_pawned_items_go_to_pawn_storage():
    # 典當倉庫與貨品倉庫分開（使用者定案，2026-12-09）。
    d = read('daemon/misc/hockshop_d.c')
    add = d[d.index('int add_pawned(object ob)'):]
    assert 'ob->move(query_pawn_storage())' in add
    q = d[d.index('object *query_pawned()'):]
    assert 'all_inventory(query_pawn_storage())' in q[:q.index('}')]


def test_daemon_adopts_old_storages_on_update():
    d = read('daemon/misc/hockshop_d.c')
    create = d[d.index('void create()'):]
    assert 'adopt_storages();' in create[:create.index('}')]
    adopt = d[d.index('void adopt_storages()\n{'):]
    assert 'children(STORAGE_FILE)' in adopt
    assert 'ob->move(pawn_storage)' in adopt


def test_retrieve_and_store_pawn():
    s = read('std/room/hockshop.c')
    r = s[s.index('int do_retrieve(string arg)'):]
    assert 'HOCKSHOP_D->query_pawn_storage()' in r[:r.index('value =')]
    st = s[s.index('int do_store(string arg)'):]
    assert 'arg == "pawn"' in st


def test_storage_look_is_grouped_and_chunked():
    s = read('std/room/hockshop_storage.c')
    look = s[s.index('varargs int do_look(object me, string arg)'):]
    assert '#define LOOK_CHUNK 6000' in s
    assert 'strlen(chunk) + strlen(line) > LOOK_CHUNK' in look


def test_each_shop_has_own_goods_storage_max_50():
    # 各當鋪貨物分開、每間最多 50 項（使用者定案，2026-12-13）。
    d = read('daemon/misc/hockshop_d.c')
    assert '#define MAX_GROUPS   50' in d
    assert 'static mapping storages' in d
    assert 'int add_goods(object ob, mixed shop)' in d
    assert 'mixed *query_groups(mixed shop)' in d
    s = read('std/room/hockshop.c')
    assert 'HOCKSHOP_D->add_goods(ob, this_object())' in s
    assert s.count('HOCKSHOP_D->query_groups(this_object())') == 2
    assert 'HOCKSHOP_D->query_storage(this_object())' in s
    assert 'HOCKSHOP_D->query_groups();' not in s


def test_pawned_item_retrieved_only_at_same_shop():
    # 在哪間當就只能在哪間贖回（使用者定案，2026-12-13）。
    s = read('std/room/hockshop.c')
    assert 'ob->set("hockshop_shop", base_name(this_object()))' in s
    r = s[s.index('int do_retrieve(string arg)'):]
    r = r[:r.index('value =')]
    assert 'ob->query("hockshop_shop") != base_name(this_object())' in r
