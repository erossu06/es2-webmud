// /d/blackwind/maze1.c — 黑風山寨（黑森林）：森林中。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
這裏是森林的深處，又高又密的樹群幾乎遮去了整片天空，周圍靜悄悄的沒半點聲息，一股寒意由心升起，你不自覺的加快腳步想離開這個地方，不過走來走去好像周圍的景物都是一樣。
LONG
    );
    set("exits", ([
        "east" : __DIR__"maze2",
        "south" : __DIR__"lake_forest1",
        "west" : __DIR__"maze_w",
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
