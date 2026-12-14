// /d/blackwind/maze4.c — 黑風山寨（黑森林）：森林中。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
這裏是森林的深處，又高又密的樹群幾乎遮去了整片天空，周圍靜悄悄的沒半點聲息，一股寒意由心升起，你邁步想走，突然感覺這地方好像和其它地方有些不同。
LONG
    );
    set("exits", ([
        "south" : __DIR__"maze3",
        "northeast" : __DIR__"dirt_path",
        "southeast" : __DIR__"maze_e",
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
