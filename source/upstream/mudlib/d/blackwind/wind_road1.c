// /d/blackwind/wind_road1.c — 黑風山寨（黑風寨）：黑風道。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "黑風道");
    set("long", @LONG
到了這裡，算是正式的進入了黑風寨中了，你看了看四周，並不會很荒涼，更令人驚訝的是，寨中的環境十分的整潔，但是偶而會吹來陣陣的冷風，讓你不禁會覺得毛骨悚然。
LONG
    );
    set("exits", ([
        "out" : __DIR__"summit_path",
        "north" : __DIR__"wind_road2",
    ]));
    set("objects", ([
        __DIR__"npc/chi_pai" : 1,
        __DIR__"npc/bandit" : 3,
    ]));
    set("map/area", "黑風寨");
    create_door("out", "寨門", "enter", 0);
    setup();
    replace_program(ROOM);
}
