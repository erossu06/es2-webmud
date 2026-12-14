// /d/chin/v48.c — 泥土路（V48）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "泥土路");
    set("long", @LONG
路到這裡忽然寬了一些，地上留著深深的車轍與雜亂的馬蹄印，幾處還散落著零星的草料。一股混著汗水與乾草的味道飄在空氣裏，看來這是歇腳換馬的地方，往來的行旅都要在此停上一停。
LONG
    );
    set("exits", ([
        "north" : __DIR__"v46",
        "west" : __DIR__"t48",
    ]));
    set("objects", ([
        "/d/chin/npc/chin_chao_tian" : 1,
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
