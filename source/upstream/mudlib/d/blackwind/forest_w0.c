// /d/blackwind/forest_w0.c — 黑風山寨（黑森林）：森林中。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
森林西緣的樹木又高又直﹐樹幹筆挺地插向天空﹐枝葉在極高處才張開﹐林下顯得格外空曠。地上散落著一些啃剩的果核和松毬﹐幾道陽光斜斜地照進來﹐落在苔蘚上泛著綠光。
LONG
    );
    set("exits", ([
        "east" : __DIR__"forest_w1",
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
