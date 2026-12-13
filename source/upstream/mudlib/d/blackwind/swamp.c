// /d/blackwind/swamp.c — 黑風山寨（黑森林）：沼澤。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "沼澤");
    set("long", @LONG
這裏是森林內部，樹群相當密，幾乎遮去整片天空，幾道透進來的陽光讓你稍微可看清周遭的景物，由於相當接近湖邊，地上是一片潮濕的泥地，形成一塊小沼澤，東邊明亮處還可看到湖面水光粼粼。
LONG
    );
    set("exits", ([
        "east" : __DIR__"lakeside_nw",
        "south" : __DIR__"forest_w1",
        "north" : __DIR__"swamp_n",
    ]));
    set("objects", ([
        __DIR__"npc/wild_duck" : 4,
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
