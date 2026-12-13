// /d/blackwind/dungeon.c — 黑風山寨（黑風寨）：地牢。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

// 門從裡面不用鑰匙也打得開﹐免得房間重置後有人被鎖在裡面出不去。
varargs int open_door(string dir, int from_other_side)
{
    mapping doors = query_doors();

    if( !from_other_side && dir == "south" && mapp(doors) && mapp(doors["south"])
    &&  (doors["south"]["status"] & DOOR_LOCKED) ) {
        unlock_door("south", "blackwind_dungeon");
        if( this_player() ) tell_object(this_player(), "你摸到鐵門內側的門閂﹐把它拔了開來。\n");
    }
    return ::open_door(dir, from_other_side);
}

void create()
{
    set("short", "地牢");
    set("long", @LONG
這裡是一間三面石壁，單面鐵門的地牢，鐵門是用約普通人手臂粗的鐵條所建成，任何神兵利器都很難能斬斷，看來這裡關的必定是武功高強之人，否則也不用如此大費周章了。
LONG
    );
    set("exits", ([
        "south" : __DIR__"passage",
    ]));
    set("objects", ([
        __DIR__"npc/sen_chun" : 1,
    ]));
    set("map/area", "黑風寨");
    set("map/layer", "地下");
    create_door("south", ([ "name" : "鐵門", "id" : ({ "south", "鐵門", "door" }), "other_side_dir" : "north",
        "status" : DOOR_CLOSED | DOOR_LOCKED, "lock" : "blackwind_dungeon" ]));
    setup();
}
