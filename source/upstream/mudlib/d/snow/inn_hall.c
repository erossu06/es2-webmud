/*---
description: 飲風客棧大堂
author: Annihilator <taedlar@gmail.com>
---*/

#include <room.h>

inherit INN;

// 恨無敵（/d/snow/npc/vicch.c）的重生由這裡管（客棧大堂是玩家登入的房間，開機後一定會載入）：
// 輪流在雪亭鎮廣場西邊、五堂鎮客棧登場；死後滿三十分鐘再出現，世上只有一個。
// 設計見 docs/NPC_VICCH.md（使用者指定，2026-12-19）。
#define VICCH          "/d/snow/npc/vicch"
#define VICCH_RESPAWN  1800
#define VICCH_SPAWNS   ({ "/d/snow/square_w", "/d/wutang/inn" })

void spawn_vicch();

void create() {
    set ("short", "客棧大堂");
    set ("long", @LONG
這裡是一家客棧的大堂﹐老舊的桌椅因為經年的使用而變得烏黑黝亮。
西邊隔著一層竹簾隱隱傳來一陣陣鍋鏟的聲音﹐大概是客棧的廚房。
靠北邊的牆壁邊上有一道通往二樓雅座的樓梯﹐樓梯下就是櫃臺。
東邊是客棧的出口﹐門口一串紙糊燈籠隨風搖擺﹐上面寫著「飲風客棧」：
意思是即使你沒有錢﹐也歡迎來這裡聊天聽書﹐喝西北風。
西南邊有一扇木門通往客棧後面的馬房。
LONG
    );
    set ("objects", ([
        "/d/snow/npc/waiter" : 1,
        "/d/snow/npc/innkeeper" : 1,
    ]));
    set ("valid_startroom", 1);
    set ("no_fight",1);
    set ("detail", ([
        "酒缸" : "你仔細地瞧了瞧酒缸上貼的紅紙﹐不得了﹐有延德年間的高粱﹐京城廖痲子酒坊火漆封印的「拔舌酒」﹐有四季紅的一品醉美人﹐還有好幾罈貼著西郊大鼓樓的陳年老酒。",
        "燈籠" : "一串紙糊的大燈籠高高地掛在屋前的旗杆上﹐共是五個﹐分別寫著「飲風客棧」四個大字﹐最下面的燈籠畫著一個葫蘆。",
        "桌椅" : "這些桌椅零零散散地放置在客棧的廳中﹐看來相當老舊了。",
        "樓梯" : "這道樓梯通往二樓的雅座跟客房。",
        "竹簾" : "竹簾用來隔開客人用膳跟廚房的爐灶﹐但是擋不住從廚房飄出來的香氣。",
        "櫃臺" : "櫃臺後面陳列著一罈罈貼著紅紙條的酒缸﹐這些是客棧掌櫃視如性命的陳年老酒﹐如果你有興趣﹐不妨問問掌櫃有關這些陳年老酒賣是不賣。",
    ]));
    set ("exits", ([
        "west" : __DIR__"inn_kitchen",
        "east" : __DIR__"square_w",
    ]));

    // The door is closed by default. The innkeeper will open it when he starts business.
    create_door ("east", "客棧大門", "west", DOOR_CLOSED);

    setup();
    //load_object("/daemon/board/wizard_board");
    load_object("/daemon/board/celestial_board");   // 天朝公告
    set("map/area", "雪亭鎮");
}

void reset()
{
    ::reset();
    spawn_vicch();
}

// 恨無敵被殺時呼叫：三十分鐘後再讓他出現（房間重整時也會再檢查一次）。
void vicch_died()
{
    set_temp("vicch/next", time() + VICCH_RESPAWN);
    remove_call_out("spawn_vicch");
    call_out("spawn_vicch", VICCH_RESPAWN);
}

void spawn_vicch()
{
    object ob;
    int i;

    if( !"/daemon/misc/pker_d"->query_enabled("vicch") ) return;   // 巫師用 pker 指令關閉了
    if( time() < query_temp("vicch/next") ) return;
    foreach( ob in children(VICCH) )
        if( clonep(ob) && environment(ob) ) return;   // 還在世上
    ob = new(VICCH);
    if( !objectp(ob) ) return;
    // 輪流：這次在哪裡登場，下次就換另一個地方。
    i = query_temp("vicch/spawn");
    ob->move(VICCH_SPAWNS[i % sizeof(VICCH_SPAWNS)]);
    set_temp("vicch/spawn", i + 1);
    // 登場時像玩家連線進入一樣。
    tell_room(environment(ob), ob->name() + "連線進入這個世界。\n", ({ ob }));
}
