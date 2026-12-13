// /d/blackwind/lake_forest2.c — 黑風山寨（黑森林）：森林中。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
雖然這邊的樹林也是十分高大，但由於靠近湖邊，不但光線相當充足，地上也長了許多的小草和野花。
LONG
    );
    set("exits", ([
        "west" : __DIR__"lakeside_e",
        "northwest" : __DIR__"lake_forest1",
        "south" : __DIR__"lake_forest3",
        "north" : __DIR__"maze_s",
    ]));
    set("objects", ([
        __DIR__"npc/wild_horse" : 4,
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
