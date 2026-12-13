// /d/blackwind/forest_path.c — 黑風山寨（黑風山）：森林小徑。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林小徑");
    set("long", @LONG
這裡是一條通往森林深處的幽靜小徑，周圍的空氣冰冰冷冷讓人心曠神怡，四周更瀰漫著淡淡薄薄的白色霧氣，讓人彷彿置身於雲境之中。
LONG
    );
    set("exits", ([
        "south" : __DIR__"foothill",
        "north" : __DIR__"forest",
        "east" : __DIR__"mist_wood1",
    ]));
    set("objects", ([
        __DIR__"npc/yellow_sparrow" : 3,
        __DIR__"npc/rabbit" : 1,
    ]));
    set("map/area", "黑風山");
    setup();
    replace_program(ROOM);
}
