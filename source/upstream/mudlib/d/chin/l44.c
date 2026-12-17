// /d/chin/l44.c — 舊貨商（L44）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit HOCKSHOP;

void create()
{
    set("short", "舊貨商");
    set("long", @LONG
一塊小小的空地，東邊連著上山的小路，你看到這兒站著一個枯瘦矮小的老婆婆，正有氣無力地叫喊著：收舊貨唷……舊貨唷……西邊有一條不起眼的小路。
LONG
    );
    set("exits", ([
        "west" : __DIR__"j44",
        "east" : __DIR__"n44",
    ]));
    set("objects", ([
        "/d/chin/npc/old_woman" : 1,
        "/d/chin/npc/town_god" : 1,   // 城隍爺：鬼魂可向他報到還陽（使用者指示，2026-12-17）
    ]));
    set("no_fight", 1);   // 當鋪是非戰區（使用者指示，2026-12-08）
    set("map/area", "青邪宮");
    setup();
    replace_program(HOCKSHOP);
}
