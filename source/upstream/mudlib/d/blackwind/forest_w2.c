// /d/blackwind/forest_w2.c — 黑風山寨（黑森林）：森林中。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
森林之中四處都是高大的樹木，幾道陽光柔和的照亮了週圍。在森林中並沒有明顯的路徑，不過除了北邊的矮樹林擋住外，其它方向都是暢通無阻。
LONG
    );
    set("exits", ([
        "west" : __DIR__"forest_w1",
        "south" : __DIR__"trail",
        "east" : __DIR__"forest_e1",
    ]));
    set("objects", ([
        __DIR__"npc/marmot" : 4,
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
