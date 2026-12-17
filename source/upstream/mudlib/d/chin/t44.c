// /d/chin/t44.c — 廣場（T44）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "廣場");
    set("long", @LONG
這是一塊被踩得結實的空地，十來輛人力車並排停在樹蔭下，車伕們三三兩兩地蹲在車旁歇著。轅木上的漆早被磨得斑駁，車輪邊沾著各地的泥土，可見這些車子都跑過不少遠路。
LONG
    );
    set("exits", ([
        "west" : __DIR__"r44",
    ]));
    set("objects", ([
        "/d/chin/npc/young_man" : 1,
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
