// /d/chin/v46.c — 驛馬車（V46）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

/* 劉尚民擋往車廂（V44）的路；擋不擋、說什麼由他自己判斷（劉愾之的信任務串，使用者，2026-12-14）。 */
int valid_leave(object me, string dir)
{
    object guard;
    string msg;

    if( dir == "north" && objectp(guard = present("liu shang min", this_object()))
    &&  function_exists("block", guard) && stringp(msg = guard->block(me)) )
        return notify_fail(msg);
    return ::valid_leave(me, dir);
}


void create()
{
    set("short", "驛馬車");
    set("long", @LONG
一輛結實的大馬車停在路中央，車身漆成暗褐色，車篷用厚厚的油布罩著，邊角已被風塵磨得發白。拉車的馬安靜地低著頭嚼著草料，馬蹄偶爾輕刨著地面，車轅上的銅鈴也跟著叮噹作響。
LONG
    );
    set("exits", ([
        "north" : __DIR__"v44",
        "south" : __DIR__"v48",
    ]));
    set("objects", ([
        "/d/chin/npc/liu_shang_min" : 1,
    ]));
    set("map/area", "青邪宮");
    setup();
}
