// /d/blackwind/trail.c — 黑風山寨（黑森林）：小徑。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小徑");
    set("long", @LONG
這條小徑隱沒在樹林和草叢之間，不仔細看還看不出來，而且小徑越走越看不清楚，前面已完全看不出有路的痕跡了，看來只好憑著自己的方向感自己去找出路來。
LONG
    );
    set("exits", ([
        "north" : __DIR__"forest_w2",
        "southwest" : "/d/qiaoyin_east/fork",
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
