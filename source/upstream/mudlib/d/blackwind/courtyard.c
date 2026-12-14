// /d/blackwind/courtyard.c — 黑風山寨（黑風寨）：庭院。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "庭院");
    set("long", @LONG
這裡是一個小小的庭院，到處都是奇花異草，還有一些松柏盆栽，不過因為無人修剪，所以枝葉長得相當凌亂，旁邊有個小水池，後面還有一間小石屋，可能是間儲藏室。
LONG
    );
    set("exits", ([
        "south" : __DIR__"east_corridor",
        "north" : __DIR__"stone_steps",
    ]));
    set("objects", ([
        __DIR__"obj/stone_buddha" : 1,
    ]));
    set("detail/小石屋", "庭院後頭的小石屋是用整塊的青石砌成﹐門口一扇厚重的石門﹐門上掛著一把石鎖。\n");
    set("map/area", "黑風寨");
    create_door("north", ([ "name" : "石門", "id" : ({ "north", "石門", "door" }), "other_side_dir" : "south",
        "status" : DOOR_CLOSED | DOOR_LOCKED, "lock" : "blackwind_stone_door" ]));
    setup();
    replace_program(ROOM);
}
