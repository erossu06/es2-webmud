// /d/qiaoyin_east/outside.c — 喬陰東郊（F8）。依使用者設計表（2026-11-16）。
// 2026-12-13 使用者指示：這格就是舊站的奉茶亭，房名、敘述改用舊站（修錯字）；往黑風山寨的山坡道改為 eastdown。

#include <room.h>
#include <command.h>

inherit ROOM;

// enter 當成一般出口（和 east 這類方向一樣）；系統的 enter 指令會先攔下，所以這裡轉給 go。
void init()
{
    ::init();
    add_action("do_enter", "enter");
}

int do_enter(string arg)
{
    if( arg && arg != "" ) return 0;
    return GO_CMD->main(this_player(), "enter");
}

void create()
{
    set("short", "奉茶亭");
    set("long", @LONG
這裏是黑山和山丘的交接處，東邊順坡而下是一片森林，遙遙可見斐縣的縣城和大海，道路往西則沿山腰而下接往喬陰縣。涼亭裏擺了幾張桌椅，放著幾桶涼茶供來往旅客飲用。一座道觀隱沒於路旁的竹林內，涼茶當是觀內道士所供。
LONG
    );
    set("exits", ([
        "enter" : __DIR__"hall",
        "eastdown" : __DIR__"mountain_road",
        "southwest" : "/d/qiaoyin/egate",
    ]));
    set("map/area", "喬陰東郊");
    setup();
}
