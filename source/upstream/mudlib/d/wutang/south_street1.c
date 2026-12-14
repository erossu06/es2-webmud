// /d/wutang/south_street1.c — 五堂鎮（N14）。房間敘述依設計表需求擴寫。
// 2026-12-13 使用者指示：敘述改回舊站原文。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "街道");
    set("long", @LONG
這裡是五堂鎮的街道，你的北邊是一個交叉路口，從這裡可以望見路口豎著一根高大的鐵旗桿，街道兩邊是一些商家，路旁種著幾株榕樹。
LONG
    );
    set("exits", ([
        "north" : __DIR__"crossroad",
        "south" : __DIR__"south_street2",
    ]));
    set("map/area", "五堂鎮");
    setup();
    replace_program(ROOM);
}
