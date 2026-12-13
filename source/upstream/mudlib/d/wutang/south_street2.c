// /d/wutang/south_street2.c — 五堂鎮（N16）。房間敘述依設計表需求擴寫。
// 2026-12-13 使用者指示：敘述改回舊站原文。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "街道");
    set("long", @LONG
這裡是五堂鎮的街道，你的東邊有一間高大的華宅，這便是五堂望族景員外府了，街道往南通往鎮外，從鎮外算起，一直到羿水邊，幾乎都是景家的產業，這附近的農家中，十個裡有七、八個是幫景家種田的，不過這幾年收成不好，景府的收入多半靠各地的錢莊號子撐持。
你的西邊是一間雜貨店，門口擺了幾張凳子。
LONG
    );
    set("exits", ([
        "north" : __DIR__"south_street1",
        "south" : __DIR__"three_way",
    ]));
    set("map/area", "五堂鎮");
    setup();
    replace_program(ROOM);
}
