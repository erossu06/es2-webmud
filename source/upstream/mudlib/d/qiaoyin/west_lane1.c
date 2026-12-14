// /d/qiaoyin/west_lane1.c — 喬陰縣（D6）。依使用者設計表（2026-10-16）。
// 2026-12-13 使用者指示：敘述改回舊站原文。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "街道");
    set("long", @LONG
這裡是喬陰縣城衙門旁的街道，附近是一些民宅與小商號，一條小巷往東邊彎進許多民宅之中，往北通過一座城樓可以出城。
LONG
    );
    set("exits", ([
        "north" : __DIR__"wgate",
        "south" : __DIR__"west_lane2",
    ]));
    set("map/area", "喬陰縣");
    setup();
    replace_program(ROOM);
}
