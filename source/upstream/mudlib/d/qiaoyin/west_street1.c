// /d/qiaoyin/west_street1.c — 喬陰縣（D10）。依使用者設計表（2026-10-16）。
// 2026-12-13 使用者指示：敘述改回舊站原文。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西大街");
    set("long", @LONG
這裡是西大街的盡頭，喬陰縣府衙門的大門就在你的西邊﹐一條小路往南通往衙門的南場﹐往北是一條比較小的街道﹐西大街往東延伸通往喬陰縣城著名的樹王墳。
LONG
    );
    set("exits", ([
        "north" : __DIR__"west_lane2",
        "east" : __DIR__"west_street2",
    ]));
    set("map/area", "喬陰縣");
    setup();
    replace_program(ROOM);
}
