// /d/blackwind/country_road.c — 黑風山寨（黑風山）：鄉間小路。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "鄉間小路");
    set("long", @LONG
你走在一條鄉下的小路上，兩旁長著一些雜草野花，你只想趕快找個地方乘乘涼，解解渴，往北望去，不遠處好像有個茶棚。
LONG
    );
    set("exits", ([
        "southeast" : __DIR__"dirt_path",
        "north" : __DIR__"foothill",
        "west" : __DIR__"weed_pile",
    ]));
    set("map/area", "黑風山");
    setup();
    replace_program(ROOM);
}
