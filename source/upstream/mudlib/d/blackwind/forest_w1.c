// /d/blackwind/forest_w1.c — 黑風山寨（黑森林）：森林中。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
森林之中四處都是高大的樹木，幾道陽光柔和的照亮了週圍。在森林中不時傳來蟲鳴鳥叫。
LONG
    );
    set("exits", ([
        "north" : __DIR__"swamp",
        "east" : __DIR__"forest_w2",
        "west" : __DIR__"forest_w0",
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
