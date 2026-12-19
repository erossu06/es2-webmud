// /daemon/misc/pker_d.c — 玩家型 PK NPC（扮成玩家、見人就打，例如恨無敵）的開關。
// 設計見 docs/NPC_VICCH.md（使用者指定，2026-12-19）。
//
// 巫師用 pker 指令（cmds/wiz/pker.c）開啟或關閉；開關存在 data/daemon/pker.o，遊戲重開後仍然記得。
// - 關閉：世上的那一隻像玩家斷線一樣消失，之後也不再重生。
// - 開啟：馬上讓他登場（不等重生時間），之後照常重生。
// 新增同類 NPC 時，在 PKERS 加一筆：名字、NPC 檔、管重生的物件與它的函式。

#include <ansi.h>

inherit F_SAVE;

#define PKERS ([ \
    "vicch": ([ "name": "恨無敵", "file": "/d/snow/npc/vicch", \
                "spawner": "/d/snow/inn_hall", "spawn": "spawn_vicch", "timer": "vicch/next" ]), \
])

mapping disabled = ([ ]);   // 被關閉的 id

void create()
{
    seteuid(getuid());
    restore();
    if( !mapp(disabled) ) disabled = ([ ]);
}

string query_save_file() { return DATA_DIR + "daemon/pker"; }

string *query_pkers() { return sort_array(keys(PKERS), 1); }

mapping query_pker(string id) { return PKERS[id]; }

int query_enabled(string id) { return !undefinedp(PKERS[id]) && !disabled[id]; }

// 目前在世上的那一隻（沒有就傳回 0）。
object query_alive(string id)
{
    mapping p = PKERS[id];

    if( !p ) return 0;
    foreach( object ob in children(p["file"]) )
        if( clonep(ob) && environment(ob) ) return ob;
    return 0;
}

// 開啟或關閉；傳回 0 表示沒有這個 id。
int set_enabled(string id, int flag)
{
    mapping p = PKERS[id];
    object ob, room, spawner;

    if( !p ) return 0;
    if( flag ) map_delete(disabled, id);
    else disabled[id] = 1;
    save();

    if( !flag ) {
        // 關閉：像玩家斷線一樣消失。
        foreach( ob in children(p["file"]) ) {
            if( !clonep(ob) ) continue;
            if( objectp(room = environment(ob)) && room != find_object(VOID_OB) )
                tell_room(room, "時空一陣波動, " + ob->name() + "瞬間由這個世界消失...\n", ({ ob }));
            destruct(ob);
        }
        return 1;
    }

    // 開啟：不等重生時間，馬上登場。
    if( !query_alive(id) && objectp(spawner = load_object(p["spawner"])) ) {
        spawner->delete_temp(p["timer"]);
        call_other(spawner, p["spawn"]);
    }
    return 1;
}
