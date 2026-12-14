// /d/qiaoyin/west_lane2.c — 喬陰縣（D8）。依使用者設計表（2026-10-16）。
// 2026-12-13 使用者指示：敘述改回舊站原文。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "街道");
    set("long", @LONG
這裡是喬陰縣城衙門旁的街道，附近多半是一些小店鋪跟民宅，街道沿著衙門圍牆往北，跟北邊的通往城外的大路連接。
LONG
    );
    set("exits", ([
        "north" : __DIR__"west_lane1",
        "west" : __DIR__"bookstore",
        "south" : __DIR__"west_street1",
    ]));
    set("objects", ([
        __DIR__"npc/crone" : 1,
    ]));
    set("map/area", "喬陰縣");
    setup();
    replace_program(ROOM);
}
