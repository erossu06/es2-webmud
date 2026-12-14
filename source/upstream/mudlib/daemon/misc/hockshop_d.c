/*---
description: 當鋪的倉庫管理（五堂鎮、李家村、喬陰縣等各間當鋪）。
design: docs/PAWNSHOP_NETWORK.md（2026-10-23；2026-12-13 改為各當鋪貨物分開）
note: - 賣斷的物品上架到「賣出的那一間」當鋪自己的貨品倉庫；各當鋪的貨物互不相通（2026-12-13）。
      - 完全相同的物品疊成一項，清單依每一項第一次進貨的先後排序。
      - 每間當鋪上架最多 MAX_GROUPS 項，滿了從該店最舊的一項整項丟掉。
      - 同一項最多上架 MAX_PER_GOODS 件，超過的不上架（賣出的玩家照常拿錢）。
      - 典當的物品（hockshop_pawned）放在典當倉庫，不上架、不算項數、不會被擠掉，
        只能在當的那一間憑當票贖回（典當物記 hockshop_shop；2026-12-13）。
      - 重開伺服器不保留（倉庫只在記憶體中）；update 這個程式時會接手現有的倉庫（adopt_storages）。
---*/

#define STORAGE_FILE "/std/room/hockshop_storage"
#define MAX_GROUPS   50      // 每間當鋪最多上架幾項（使用者定案，2026-12-13；原本三間共用 200 項）
#define MAX_PER_GOODS 10     // 同一項最多上架幾件，超過的不上架（使用者定案，2026-10-25）

static mapping storages = ([]);  // 各當鋪的貨品倉庫：當鋪房間檔名 -> 倉庫
static object pawn_storage;      // 典當倉庫：只放典當物（各當鋪共用）
static int seq;

void adopt_storages();

void create()
{
    seteuid(getuid());
    adopt_storages();
}

// 當鋪的代號：當鋪房間的檔名（例如 /d/lee/pawnshop）。傳當鋪房間、該店的貨品倉庫或檔名都可以。
string shop_key(mixed shop)
{
    if( objectp(shop) ) return shop->query("shop_key") ? shop->query("shop_key") : base_name(shop);
    if( stringp(shop) && strlen(shop) ) return shop;
    return 0;
}

object new_storage(string shop)
{
    object room = new(STORAGE_FILE), ob;
    string name;

    room->set("shop_ob", this_object());
    if( !shop ) {
        room->set("pawn_storage", 1);
        room->set("short", "當鋪的典當倉庫");
        return room;
    }
    room->set("shop_key", shop);
    ob = find_object(shop);
    name = ob ? ob->query("short") : 0;
    room->set("short", (stringp(name) ? name : "當鋪") + "的貨品倉庫");
    return room;
}

// update 這個程式（或倉庫程式）時，舊的倉庫還留在記憶體裡。重新載入時把舊倉庫裡的東西
// 搬進新的倉庫：各店的貨進同一間店的新貨品倉庫、典當物進典當倉庫，玩家手上的當票照樣能贖回。
// 2026-12-13 以前三間當鋪共用的舊貨品倉庫沒有標記是哪一間店，分不出歸屬，裡面賣斷的貨直接清掉
// （與重開伺服器的結果相同）；典當物照常保留。
void adopt_storages()
{
    object *old = filter_array(children(STORAGE_FILE), (: clonep :));
    string key;

    if( !sizeof(old) ) return;
    pawn_storage = new_storage(0);
    foreach(object room in old) {
        if( !objectp(room) || room == pawn_storage ) continue;
        key = room->query("shop_key");
        foreach(object ob in all_inventory(room)) {
            if( ob->query("hockshop_pawned") ) ob->move(pawn_storage);
            else if( userp(ob) || living(ob) ) ob->move(pawn_storage);
            else if( !key ) destruct(ob);
            else {
                if( undefinedp(storages[key]) ) storages[key] = new_storage(key);
                if( ob->query("hockshop_seq") > seq ) seq = ob->query("hockshop_seq");
                ob->move(storages[key]);
            }
        }
        destruct(room);
    }
}

// 常駐，不讓系統清掉（清掉的話倉庫裡的貨會跟著消失）。
int clean_up() { return 1; }

// 某間當鋪的貨品倉庫。
object query_storage(mixed shop)
{
    string key = shop_key(shop);

    if( !key ) return 0;
    if( !objectp(storages[key]) ) storages[key] = new_storage(key);
    return storages[key];
}

// 巫師查詢用：({ 當鋪檔名, ... })
string *query_shops() { return keys(storages); }

object query_pawn_storage()
{
    if( !objectp(pawn_storage) ) pawn_storage = new_storage(0);
    return pawn_storage;
}

int is_pawned(object ob) { return ob->query("hockshop_pawned") ? 1 : 0; }

// 完全相同的物品才疊在一起：同一個物品檔、名稱、價值、能力（附加值）、詞綴都一樣。
// 本來就是一疊的物品（饅頭等）每一疊各自一項；上架時由 add_goods() 併進同種的那一疊。
string goods_key(object ob)
{
    if( function_exists("query_amount", ob) ) return "combined:" + file_name(ob);
    return sprintf("%s|%s|%d|%O|%O|%O", base_name(ob), "" + ob->query("name"),
        ob->query("value"), ob->query("affix"),
        ob->query("apply_weapon"), ob->query("apply_armor"));
}

// 物品上架時記下疊加的依據（hockshop_key），之後排清單不必每件重算。
string query_key(object ob)
{
    string key = ob->query("hockshop_key");

    if( !stringp(key) ) ob->set("hockshop_key", key = goods_key(ob));
    return key;
}

// 某間當鋪上架的貨物，依項分組並依第一次進貨的先後排序：({ ({ 物品, ... }), ... })
mixed *query_groups(mixed shop)
{
    mapping groups = ([]), first = ([]);
    string *keys, key;
    int s;
    object room = query_storage(shop);

    if( !room ) return ({});
    foreach(object ob in all_inventory(room)) {
        if( is_pawned(ob) ) continue;
        key = query_key(ob);
        s = ob->query("hockshop_seq");
        if( undefinedp(groups[key]) ) { groups[key] = ({ ob }); first[key] = s; }
        else {
            groups[key] += ({ ob });
            if( s < first[key] ) first[key] = s;
        }
    }
    keys = sort_array(keys(groups), (: $(first)[$1] - $(first)[$2] :));
    return map_array(keys, (: $(groups)[$1] :));
}

// 典當物：({ 物品, ... })
object *query_pawned()
{
    return filter_array(all_inventory(query_pawn_storage()), (: is_pawned :));
}

// 賣斷的物品上架到 shop 這間當鋪。新的一項要上架而該店已滿 MAX_GROUPS 項時，從該店最舊的一項整項丟掉。
int add_goods(object ob, mixed shop)
{
    object room = query_storage(shop);
    mixed *groups;
    mapping seen = ([]);
    string key, k;
    int found, same;

    if( !objectp(ob) ) return 0;
    if( !room ) { destruct(ob); return 0; }
    ob->delete("hockshop_pawned");

    // 本來就是一疊的物品：放進倉庫不會自動合併，所以併進已上架的同種那一疊（整疊一起賣）。
    if( function_exists("query_amount", ob) )
        foreach(object old in all_inventory(room))
            if( old != ob && !is_pawned(old) && base_name(old) == base_name(ob) ) {
                old->add_amount(ob->query_amount());
                destruct(ob);
                return 1;
            }

    ob->delete("hockshop_key");
    key = query_key(ob);
    // 先只數有幾項、這一項是否已上架；需要丟掉舊貨時才排清單（一次賣很多件時省運算）。
    foreach(object o in all_inventory(room)) {
        if( is_pawned(o) ) continue;
        k = query_key(o);
        if( k == key ) { found = 1; same++; }
        seen[k] = 1;
    }
    // 這一項已有 MAX_PER_GOODS 件：這一件不上架（賣出的玩家照常拿錢，由當鋪房間處理）。
    if( same >= MAX_PER_GOODS ) {
        destruct(ob);
        return 0;
    }
    if( !found && sizeof(seen) >= MAX_GROUPS ) {
        groups = query_groups(room);
        while( sizeof(groups) >= MAX_GROUPS ) {
            foreach(object old in groups[0])
                if( objectp(old) ) destruct(old);
            groups = groups[1..];
        }
    }
    ob->set("hockshop_seq", ++seq);
    return ob->move(room);
}

// 典當物收進典當倉庫（不上架）。
int add_pawned(object ob)
{
    if( !objectp(ob) ) return 0;
    ob->set("hockshop_pawned", 1);
    return ob->move(query_pawn_storage());
}
