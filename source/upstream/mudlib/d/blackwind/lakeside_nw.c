// /d/blackwind/lakeside_nw.c — 黑風山寨（黑森林）：湖畔。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "湖畔");
    set("long", @LONG
這邊是大湖的西北岸，遍地長滿了翠綠色的青草和野花，再往西，映著日光隱隱反射出亮光，這邊岩石的材質真是奇異。
LONG
    );
    set("exits", ([
        "east" : __DIR__"lake_forest1",
        "southeast" : __DIR__"lakeside_e",
        "west" : __DIR__"swamp",
    ]));
    set("objects", ([
        __DIR__"npc/deer" : 4,
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
