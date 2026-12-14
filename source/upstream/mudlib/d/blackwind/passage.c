// /d/blackwind/passage.c — 黑風山寨（黑風寨）：地下通道。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "地下通道");
    set("long", @LONG
這裡是獄卒看守俘虜的地方，擺放著一張木桌及一張木椅，牆上兩盞石頭油燈照著這裡，火焰輕輕搖晃著，可以感覺得出來由上方似乎有些風穿透了進來，北邊是一間地牢。
LONG
    );
    set("exits", ([
        "north" : __DIR__"dungeon",
        "southwest" : __DIR__"tunnel",
    ]));
    set("objects", ([
        __DIR__"npc/guan_pai" : 1,
    ]));
    set("map/area", "黑風寨");
    set("map/layer", "地下");
    create_door("north", ([ "name" : "鐵門", "id" : ({ "north", "鐵門", "door" }), "other_side_dir" : "south",
        "status" : DOOR_CLOSED | DOOR_LOCKED, "lock" : "blackwind_dungeon" ]));
    setup();
    replace_program(ROOM);
}
