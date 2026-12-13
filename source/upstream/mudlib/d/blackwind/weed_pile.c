// /d/blackwind/weed_pile.c — 黑風山寨（黑風山）：雜草堆。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "雜草堆");
    set("long", @LONG
這裡是一堆雜草堆，堆放著一些乾掉的雜草，可能是附近的店家為了整潔美觀所除下的草，就乾脆堆在這裡曬乾，還可以當作柴火呢。
LONG
    );
    set("exits", ([
        "east" : __DIR__"country_road",
    ]));
    set("objects", ([
        __DIR__"npc/injured_man" : 1,
    ]));
    set("map/area", "黑風山");
    setup();
    replace_program(ROOM);
}
