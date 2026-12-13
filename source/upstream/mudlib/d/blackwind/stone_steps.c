// /d/blackwind/stone_steps.c — 黑風山寨（黑風寨）：小石屋。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

// 門從裡面不用鑰匙也打得開﹐免得房間重置後有人被鎖在裡面出不去。
varargs int open_door(string dir, int from_other_side)
{
    mapping doors = query_doors();

    if( !from_other_side && dir == "south" && mapp(doors) && mapp(doors["south"])
    &&  (doors["south"]["status"] & DOOR_LOCKED) ) {
        unlock_door("south", "blackwind_stone_door");
        if( this_player() ) tell_object(this_player(), "你摸到石門內側的門閂﹐把它拔了開來。\n");
    }
    return ::open_door(dir, from_other_side);
}

void create()
{
    set("short", "小石屋");
    set("long", @LONG
石屋裏又暗又悶﹐靠牆堆著幾捆麻繩和破舊的兵器架﹐看來是間儲藏室。屋角的地板掀開了一塊﹐露出一道往下延伸的石階﹐一股陰冷潮濕的氣味從底下直冒上來﹐叫人背脊發涼。
LONG
    );
    set("exits", ([
        "south" : __DIR__"courtyard",
        "down" : __DIR__"tunnel",
    ]));
    set("map/area", "黑風寨");
    create_door("south", ([ "name" : "石門", "id" : ({ "south", "石門", "door" }), "other_side_dir" : "north",
        "status" : DOOR_CLOSED | DOOR_LOCKED, "lock" : "blackwind_stone_door" ]));
    setup();
}
