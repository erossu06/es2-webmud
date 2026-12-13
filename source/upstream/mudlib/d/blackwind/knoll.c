// /d/blackwind/knoll.c — 黑風山寨（黑森林）：小丘陵。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小丘陵");
    set("long", @LONG
這個小丘陵孤獨的聳立在森林和大湖間，丘陵上一片的青草，隨風吹拂成浪波動，幾棵小樹零散的點綴其間。
LONG
    );
    set("exits", ([
        "east" : __DIR__"lake_forest3",
        "south" : __DIR__"clearing",
    ]));
    set("objects", ([
        __DIR__"npc/wild_goat" : 4,
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
