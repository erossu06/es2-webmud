// /d/blackwind/lakeside_e.c — 黑風山寨（黑森林）：湖畔。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "湖畔");
    set("long", @LONG
你終於走出森林，溫暖耀眼的陽光一掃森林的陰霾。眼前是一個大湖，湖邊長滿豐厚的小草野花，如此山光水景彷若世外桃源，舒爽的感覺油然而生，你開始覺得不枉冒險進入森林一趟。
LONG
    );
    set("exits", ([
        "north" : __DIR__"lake_forest1",
        "northwest" : __DIR__"lakeside_nw",
        "east" : __DIR__"lake_forest2",
    ]));
    set("objects", ([
        __DIR__"npc/buffalo" : 3,
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
