// /d/blackwind/lake_forest1.c — 黑風山寨（黑森林）：森林中。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
這裏是森林內部，樹群越來越密而且越來越高，幾乎遮去整片天空，幾道透進來的陽光讓你稍微可看清周遭的景物，南邊明亮處可以看到水光粼粼，朝那邊走去可走回湖邊。
LONG
    );
    set("exits", ([
        "north" : __DIR__"maze1",
        "south" : __DIR__"lakeside_e",
        "west" : __DIR__"lakeside_nw",
        "southeast" : __DIR__"lake_forest2",
    ]));
    set("objects", ([
        __DIR__"npc/bandit_rough" : 1,
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
