// /daemon/misc/clan_d.c — 幫派身分令牌（原名幫派信物）與幫派專屬房間的管理。
// 設計見 docs/CLAN_HALL.md（使用者指示，2026-12-06）。
//
// 負責四件事：
//   1. 幫派房間：/d/clan 的十二個範本（大門、大廳、珍寶閣、庫房內、演武場、木樁林、靈丹閣、練功房），
//      每個幫派第一次有人進去時才各複製一份，之後一直留著；不同幫派的複本互相看不到、走不過去。
//   2. checkin：在雪亭驛（/d/snow/post_office），持有信物的幫眾進入自己幫派的大門；巫師可指定幫派。
//      入口 2026-12-14 從雪亭鎮廣場西邊搬到雪亭驛（使用者指示）。
//   3. 還陽補發：被殺時信物毀掉，主人還陽、醒過來後自動補一個；多帶的信物整理成一個。
//   4. 幫派佈告欄：每個幫派的大廳各掛一面，留言依幫派序號分開存（使用者指示，2026-12-07）。
//   5. 離線發放與回收：巫師用 clanset 處理不在線上的人時，先記在這裡，
//      等那人上線、信物自動載入時再套用（見 /cmds/arch/clanset.c）。
//   6. 解散幫派：巫師用 clanset -d 解散，名單上的位置空下來（其他幫派的佈告欄序號不變），
//      房間拆掉、佈告欄留言刪除；線上幫眾立刻除籍，離線的等上線時除籍（使用者指示，2026-12-09）。

#include <ansi.h>

inherit F_SAVE;

#define SYMBOL       "/obj/clan_mark"
#define CLAN_BOARD   "/daemon/board/clan_board"
#define CLANSET_CMD  "/cmds/arch/clanset"
#define ENTRANCE     "/d/snow/post_office"
// 已經不是幫眾、起點卻還在幫派大廳的人，改落在這裡（沒有跟著入口搬家）。
#define LEFT_ROOM    "/d/snow/square_w"
// 每個幫派的房間：代號 -> 範本，十二間各一個範本，放在 /d/clan（使用者指示，2026-12-07）。
#define ROOM_FILES   ([ "gate"     : "/d/clan/gate", \
                        "hall"     : "/d/clan/hall", \
                        "treasure" : "/d/clan/treasure", \
                        "vault"    : "/d/clan/vault", \
                        "arena_w"  : "/d/clan/arena_w", \
                        "arena_e"  : "/d/clan/arena_e", \
                        "stake_w"  : "/d/clan/stake_w", \
                        "stake_e"  : "/d/clan/stake_e", \
                        "herb_n"   : "/d/clan/herb_n", \
                        "herb_s"   : "/d/clan/herb_s", \
                        "train_n"  : "/d/clan/train_n", \
                        "train_s"  : "/d/clan/train_s" ])
// 出口：({ 從哪間, 方向, 到哪間 })。
//                       庫房內
//                         |（enter／out）
//           靈丹閣      珍寶閣      練功房
//             |           |           |
//  木樁林 - 西演武場 - 幫派大廳 - 東演武場 - 木樁林
//             |           |           |
//           靈丹閣     幫派大門     練功房
#define ROOM_LINKS   ({ \
    ({ "gate",     "north", "hall"     }), ({ "hall",     "south", "gate"     }), \
    ({ "hall",     "north", "treasure" }), ({ "treasure", "south", "hall"     }), \
    ({ "treasure", "enter", "vault"    }), ({ "vault",    "out",   "treasure" }), \
    ({ "hall",     "west",  "arena_w"  }), ({ "arena_w",  "east",  "hall"     }), \
    ({ "hall",     "east",  "arena_e"  }), ({ "arena_e",  "west",  "hall"     }), \
    ({ "arena_w",  "west",  "stake_w"  }), ({ "stake_w",  "east",  "arena_w"  }), \
    ({ "arena_e",  "east",  "stake_e"  }), ({ "stake_e",  "west",  "arena_e"  }), \
    ({ "arena_w",  "north", "herb_n"   }), ({ "herb_n",   "south", "arena_w"  }), \
    ({ "arena_w",  "south", "herb_s"   }), ({ "herb_s",   "north", "arena_w"  }), \
    ({ "arena_e",  "north", "train_n"  }), ({ "train_n",  "south", "arena_e"  }), \
    ({ "arena_e",  "south", "train_s"  }), ({ "train_s",  "north", "arena_e"  }), \
})
// 舊版放在雪亭鎮的幫派房間檔案已刪除（使用者指示，2026-12-07）。以前把舊大廳存成起點的人，
// 上線時信物載入（settle）就把起點改到新的幫派大廳；已經不是幫眾的改到雪亭鎮廣場西邊。
#define LEGACY_PREFIX "/d/snow/clan_"
#define NEW_HALL      "/d/clan/hall"

#define REVIVE_CHECK 5          // 幾秒看一次死者還陽了沒
#define REVIVE_LIMIT 10800      // 等還陽最多等多久（秒）

// 巫師發放過的幫派名稱，依建立先後排列。解散的幫派位置換成 0，留住其他幫派的序號。
string *clans = ({});
// 已解散的幫派名稱：離線幫眾上線時據此除籍；重新設立同名幫派時移除。
string *dissolved = ({});
// 離線發放與回收：玩家 id -> 幫派名稱，或 "none" 表示回收。
mapping pending = ([]);

// 以下不存檔。
static mapping rooms = ([]);    // 幫派名稱 -> ([ 房間代號 : 房間 ])
static mapping revive = ([]);   // 等還陽的人 -> 開始等的時間

void adopt_rooms();
int is_dissolved(string name);
void watch_revive(object owner);
void hang_board(string name, object hall);

void create()
{
    seteuid(getuid());
    restore();
    if( !pointerp(clans) ) clans = ({});
    if( !mapp(pending) ) pending = ([]);
    if( !pointerp(dissolved) ) dissolved = ({});
    adopt_rooms();
}

// 這個程式重新載入（update）時，把遊戲裡已經有的幫派房間複本認回來，
// 房間與地上的東西都保留，直到伺服器重開（使用者指示，2026-12-06）。
// 舊版雪亭鎮的複本不認回：新的十二間會在下一次有人 checkin 時另外做出來。
void adopt_rooms()
{
    string file, key, name;
    object ob, cur;
    int n, m;

    foreach(key, file in ROOM_FILES) {
        // 範本（例如 /d/clan/hall 本身）沒人進去，久了會被系統清掉；複本照樣在，
        // children() 依檔名找得到，所以不必等範本在記憶體裡（使用者指示，2026-12-09）。
        foreach(ob in children(file)) {
            if( !clonep(ob) || !stringp(name = ob->query("clan_name")) ) continue;
            if( ob->query("clan_room_key") != key || is_dissolved(name) ) continue;
            if( !mapp(rooms[name]) ) rooms[name] = ([]);
            // 以前的版本認不回來時會另做一間，新舊兩間並存：認編號最大（最新做的）那間，
            // 它才是 checkin 走得到、出口接好的那一套。
            if( objectp(cur = rooms[name][key]) ) {
                sscanf(file_name(cur), "%*s#%d", n);
                sscanf(file_name(ob), "%*s#%d", m);
                if( m < n ) continue;
            }
            rooms[name][key] = ob;
        }
    }
    foreach(name in keys(rooms))
        if( objectp(rooms[name]["hall"]) ) hang_board(name, rooms[name]["hall"]);
}

string query_save_file() { return DATA_DIR + "daemon/clan"; }

// 房間複本與等還陽的人都在記憶體裡，有就不清除。
int clean_up(int inherited) { return 1; }

string *query_clans() { return filter(clans, (: stringp :)); }

int is_clan(string name) { return stringp(name) && member_array(name, clans) >= 0; }

int is_dissolved(string name) { return stringp(name) && member_array(name, dissolved) >= 0; }

// ---------- 幫中暱稱（ccmd nick 設定，clans 列表顯示） ----------
// 網頁版的字型裡，中文、全形符號佔兩格，但希臘字母、框線、°、×、‧、波浪號∼這些符號只佔一格左右，
// 跟 zMUD 的兩格不同，夾在暱稱裡 clans 列表就會對不齊（使用者回報，2026-12-19）。
// 所以暱稱只收：半形英數符號、中文與全形符號（U+2E80 以後），以及下面這些在網頁版也是兩格的符號。
#define NICK_WIDE_SYMBOLS "—‥…※←↑→↓↖↗↘↙∕√∞∟∠∥∩∪∫∮∴∵≠≡⊕⊙⊥⊿①②③④⑤⑥⑦⑧⑨⑩⑴⑵⑶⑷⑸⑹⑺⑻⑼⑽■□▲△▼▽◆◇○◎●◢◣◤◥★☆☉"

// 一個字在畫面上佔幾格：半形 1 格，中文與全形符號 2 格，網頁版只佔一格的符號回傳 0（不收）。
int nick_char_width(string ch)
{
    if( strlen(ch) == 1 ) return 1;
    if( ch >= "\xe2\xba\x80" || strsrch(NICK_WIDE_SYMBOLS, ch) != -1 ) return 2;
    return 0;
}

// 整理暱稱：各種窄的波浪號一律換成全形「～」；還有網頁版寬度不一的符號就回傳 0。
string clean_nick(string nick)
{
    string out = "";

    if( !stringp(nick) ) return 0;
    foreach( string ch in explode(nick, "") ) {
        // 數學的波浪號（U+223C）、附加波浪號（U+02DC）、波紋破折號（U+301C），用位元組寫，原始碼才不會出現 Big5 沒有的字。
        if( ch == "\xe2\x88\xbc" || ch == "\xcb\x9c" || ch == "\xe3\x80\x9c" ) ch = "～";
        if( !nick_char_width(ch) ) return 0;
        out += ch;
    }
    return out;
}

// 暱稱的寬度（格數）；先用 clean_nick 整理過再算。
int nick_width(string nick)
{
    int w = 0;

    foreach( string ch in explode(nick, "") ) w += nick_char_width(ch);
    return w;
}

// ---------- 巫師發放（只接受 clanset 指令呼叫） ----------

private int from_clanset()
{
    return previous_object() && base_name(previous_object()) == CLANSET_CMD;
}

int register_clan(string name)
{
    if( !from_clanset() || !stringp(name) ) return 0;
    if( member_array(name, clans) < 0 ) {
        clans += ({ name });
        dissolved -= ({ name });
        save();
    }
    return 1;
}

int set_pending(string id, string name)
{
    if( !from_clanset() || !stringp(id) ) return 0;
    if( stringp(name) ) pending[id] = name;
    else map_delete(pending, id);
    save();
    return 1;
}

string query_pending(string id) { return pending[id]; }

// 把玩家設成某幫派的幫眾，或清掉幫派資料。clanset 與上線套用共用。
private void apply_clan(object who, string name)
{
    if( name == "none" ) {
        who->delete("clan/clan_name");
        who->delete("clan/clan_level");
        who->delete("clan/rank");
        who->delete("clan/nick");
        who->delete("clan/elder");
        return;
    }
    who->set("clan/clan_name", name);
    who->set("clan/clan_level", 1);
    who->set("clan/rank", "幫眾");
    who->set("clan/nick", "無");
    who->delete("clan/elder");
}

int grant(object who, string name)
{
    if( !from_clanset() || !objectp(who) || !stringp(name) ) return 0;
    apply_clan(who, name);
    map_delete(pending, who->query("id"));
    save();
    return 1;
}

// 幫派解散時除去一位幫眾的幫籍：收回信物，起點是幫派大廳的改到雪亭鎮廣場西邊。
// 上線載入信物時（settle）由信物自己消失，不在這裡拆（keep_symbol）。
private void dissolve_member(object who, string name, int keep_symbol)
{
    object ob;

    apply_clan(who, "none");
    if( who->query("startroom") == NEW_HALL ) who->set("startroom", LEFT_ROOM);
    if( !keep_symbol )
        while( objectp(ob = present("clan mark", who)) ) destruct(ob);
    tell_object(who, HIY "你所屬的" + name + "已經解散﹐那塊身分令牌也已收回。\n" NOR);
}

// 解散幫派。回傳該幫派原本的序號（佈告欄 clan_N 的 N），失敗回傳 0。
int dissolve_clan(string name)
{
    int idx;
    string id;
    object room, ob;
    mapping rs;

    if( !from_clanset() || !is_clan(name) ) return 0;
    idx = member_array(name, clans);
    clans[idx] = 0;
    if( member_array(name, dissolved) < 0 ) dissolved += ({ name });
    foreach(id in keys(pending))
        if( pending[id] == name ) map_delete(pending, id);
    save();

    // 房間裡的人送回雪亭鎮廣場，房間連同地上的東西、佈告欄一起拆掉。
    if( mapp(rs = rooms[name]) ) {
        foreach(room in values(rs)) {
            if( !objectp(room) ) continue;
            foreach(ob in all_inventory(room)) {
                if( !userp(ob) ) continue;
                tell_object(ob, "四周的屋宇樓閣忽然像一場夢般散去﹐你回到了雪亭鎮廣場。\n");
                ob->move("/d/snow/square");
            }
            destruct(room);
        }
        map_delete(rooms, name);
    }
    // 佈告欄的留言存檔（要在佈告欄拆掉之後刪，免得拆的時候又存回去）。
    rm(DATA_DIR + "board/clan_" + (idx + 1) + ".o");

    // 線上的幫眾立刻除籍；離線的等上線、信物載入時（settle）再除籍。
    foreach(ob in users()) {
        if( ob->query("clan/clan_name") != name ) continue;
        dissolve_member(ob, name, 0);
#ifdef SAVE_USER
        ob->save();
#endif
    }
    return idx + 1;
}

// 起點還是舊版雪亭鎮幫派房間的，改到新的幫派大廳（不是幫眾的改到雪亭鎮廣場西邊）。
private void fix_startroom(object owner)
{
    string room = owner->query("startroom");

    if( !stringp(room) || strsrch(room, LEGACY_PREFIX) != 0 ) return;
    owner->set("startroom", stringp(owner->query("clan/clan_name")) ? NEW_HALL : LEFT_ROOM);
}

// ---------- 令牌載入時的處理（/obj/clan_mark.c 的 autoload 呼叫） ----------

// 回傳 0 表示這枚信物不該存在（已被回收），由信物自行消失。
int settle(object owner)
{
    string id, name;

    if( !objectp(owner) || !userp(owner) ) return 1;
    id = owner->query("id");
    if( stringp(name = pending[id]) ) {
        apply_clan(owner, name);
        map_delete(pending, id);
        save();
        if( name == "none" )
            tell_object(owner, HIY "你被除去了幫籍﹐那塊身分令牌也已收回。\n" NOR);
        else
            tell_object(owner, HIY "你收到一塊" + name + "的身分令牌﹐從此便是" + name + "的一員了。\n" NOR);
    }
    // 離線時幫派被解散了。
    if( is_dissolved(name = owner->query("clan/clan_name")) )
        dissolve_member(owner, name, 1);
    fix_startroom(owner);
    return stringp(owner->query("clan/clan_name"));
}

// ---------- 還陽補發 ----------
// 2026-12-09 修正：還陽後會「昏迷不醒」一陣子（make_living_faint），昏迷時負重上限是 0，
// 信物放不進身上；舊程式不管有沒有放成功都把人從等候名單刪掉，所以從沒補發成功。
// 現在改成等主人醒過來才補，並由 ensure_symbol 一併整理多出來的信物。

// 幫眾身上的信物整理成剛好一個：多的毀掉；沒有就補一個（昏迷中先記下，醒來再補）。
// 回傳 1 表示這次補發了一個新的信物。還陽（城隍爺報到、廟裡的漩渦）時，在昏倒之前呼叫，
// 讓人昏倒時身上就已經有信物（使用者指示，2026-12-09）。昏迷中放不進身上，才等醒來再補。
int ensure_symbol(object owner)
{
    object *syms, sym;
    int i;

    if( !objectp(owner) || !userp(owner) ) return 0;
    syms = filter(all_inventory(owner), (: base_name($1) == SYMBOL :));
    if( !stringp(owner->query("clan/clan_name")) ) return 0;
    for( i = 1; i < sizeof(syms); i++ ) destruct(syms[i]);
    if( sizeof(syms) ) return 0;
    if( !living(owner) ) {
        watch_revive(owner);
        return 0;
    }
    sym = new(SYMBOL);
    if( !sym ) return 0;
    if( !sym->move(owner) ) {
        destruct(sym);
        watch_revive(owner);
        return 0;
    }
    // 悄悄補回，不另外敘述（使用者指示，2026-12-09）。
    return 1;
}

void watch_revive(object owner)
{
    if( !objectp(owner) || !userp(owner) ) return;
    if( undefinedp(revive[owner]) ) revive[owner] = time();
    if( find_call_out("check_revive") < 0 )
        call_out("check_revive", REVIVE_CHECK);
}

void check_revive()
{
    object ob;

    foreach(ob in keys(revive)) {
        if( !objectp(ob) ) continue;
        if( time() - revive[ob] > REVIVE_LIMIT ) {
            map_delete(revive, ob);
            continue;
        }
        // 還是鬼魂、或還陽後還昏迷著，下一輪再看。
        if( ob->query("life_form") == "ghost" || !living(ob) ) continue;
        map_delete(revive, ob);
        ensure_symbol(ob);
    }
    revive = filter(revive, (: objectp($1) :));
    if( sizeof(revive) ) call_out("check_revive", REVIVE_CHECK);
}

// ---------- 幫派房間 ----------

// 大廳沒有佈告欄就掛一面。留言存檔以幫派建立的先後序號區分（clan_1、clan_2…），
// 幫派名稱是中文，不拿來當檔名。
void hang_board(string name, object hall)
{
    object board;
    int idx;

    if( !objectp(hall) || present("clan board", hall) ) return;
    // 早年用舊辦法建立、不在名單上的幫派，補登進名單，才有固定的序號。
    if( (idx = member_array(name, clans)) < 0 ) {
        clans += ({ name });
        save();
        idx = sizeof(clans) - 1;
    }
    board = new(CLAN_BOARD);
    if( !objectp(board) ) return;
    board->set("board_id", "clan_" + (idx + 1));
    board->setup();
    if( !board->move(hall) ) destruct(board);
}

// 取得某幫派某一間房間的複本；缺了就補做，並重新接好三間的出口。
object query_room(string name, string which)
{
    mapping rs;
    string key, file;
    int rebuilt;

    if( !stringp(name) || undefinedp(ROOM_FILES[which]) ) return 0;
    if( is_dissolved(name) ) return 0;
    rs = rooms[name];
    if( !mapp(rs) ) rs = rooms[name] = ([]);

    foreach(key, file in ROOM_FILES) {
        if( objectp(rs[key]) ) continue;
        rs[key] = new(file);
        if( !objectp(rs[key]) ) return 0;
        rs[key]->set("clan_name", name);
        rs[key]->set("clan_room_key", key);
        rebuilt = 1;
    }
    if( rebuilt ) {
        foreach(key in keys(rs)) rs[key]->set("exits", ([]));
        foreach(mixed *link in ROOM_LINKS)
            rs[link[0]]->set("exits/" + link[1], file_name(rs[link[2]]));
        rs["gate"]->set("exits/out", "/d/snow/square");
    }
    hang_board(name, rs["hall"]);
    return rs[which];
}

// 範本收到人時，找出他自己幫派的同一間。
object query_room_by_file(string name, string file)
{
    string key, f;

    foreach(key, f in ROOM_FILES)
        if( f == file ) return query_room(name, key);
    return query_room(name, "gate");
}

// checkin：信物與雪亭驛（巫師用）都呼叫這裡。
int do_checkin(object me, string arg)
{
    string name;
    object env, hall;

    if( !objectp(me) || !objectp(env = environment(me)) ) return 0;
    if( base_name(env) != ENTRANCE ) return 0;

    if( wizardp(me) && stringp(arg) && arg != "" ) {
        if( !is_clan(arg) )
            return notify_fail("沒有這個幫派。目前的幫派有﹕" + implode(query_clans(), "、") + "\n");
        name = arg;
    } else {
        name = me->query("clan/clan_name");
        if( !stringp(name) || (!wizardp(me) && !present("clan mark", me)) ) {
            if( wizardp(me) )
                return notify_fail(sizeof(query_clans())
                    ? "要去哪一個幫派﹖目前的幫派有﹕" + implode(query_clans(), "、") + "\n"
                    : "目前還沒有任何幫派。\n");
            return 0;
        }
    }

    if( me->is_busy() ) return notify_fail("你現在正忙著呢。\n");
    if( me->is_fighting() ) return notify_fail("你正與人交手﹐脫不開身。\n");

    if( !objectp(hall = query_room(name, "gate")) )
        return notify_fail("一時之間﹐你竟找不著回幫的門路。\n");

    // 離開時不給原地的人看到任何敘述（使用者指示，2026-12-14）。
    if( !me->move(hall) ) return 1;
    message("vision", me->name() + "走了進來。\n", hall, me);
    return 1;
}
