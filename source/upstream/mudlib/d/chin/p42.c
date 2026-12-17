// /d/chin/p42.c — 上山小路（P42）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "上山小路");
    set("long", @LONG
你現在在通往青邪宮的路上，兩旁有許多茂密的枝蔭，地上有許多的落葉，在你的身邊有許多的武林人士正在往青邪宮去參加盛會，看他們步履輕盈，眼光內斂的樣子，應都是一些高手。
LONG
    );
    set("exits", ([
        "southup" : __DIR__"n44",
        "southdown" : __DIR__"p44",
    ]));
    set("objects", ([
        "/d/npc/lieutenant" : 2,
        "/d/chin/npc/jen_commando" : 1,
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
