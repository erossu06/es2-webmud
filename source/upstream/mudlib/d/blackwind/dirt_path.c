// /d/blackwind/dirt_path.c — 黑風山寨（黑風山）：泥土小徑。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "泥土小徑");
    set("long", @LONG
你走到了一處濕地，四周都是一些蕨類，還有一些熱帶的植物，南邊有一處森林，所以有一些小動物，像蟾蜍，四腳蛇等等，都時常會出沒在這裡，北邊的地面就乾多了，也不像這裡這麼陰涼，西南方則是一片樹林。
LONG
    );
    set("exits", ([
        "southwest" : __DIR__"maze4",
        "northwest" : __DIR__"country_road",
    ]));
    set("objects", ([
        __DIR__"npc/green_snake" : 2,
    ]));
    set("map/area", "黑風山");
    setup();
    replace_program(ROOM);
}
