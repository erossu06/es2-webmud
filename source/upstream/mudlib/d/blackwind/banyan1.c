// /d/blackwind/banyan1.c — 黑風山寨（黑風寨）：老榕道。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "老榕道");
    set("long", @LONG
這裡是一條長長的黑色泥土路，而且周圍都是樹鬚及地的老榕樹，可見這裡年代已經相當久遠，樹葉相當茂密覆蓋了整條路，些許陽光勉強地從樹葉間隙灑了進來，周圍微風徐徐吹來，使人覺得心曠神怡，如果這裡不是山寨，還真是一個聊天歇息的好地方呢。
LONG
    );
    set("exits", ([
        "south" : __DIR__"wind_road2",
        "north" : __DIR__"banyan2",
        "east" : __DIR__"instructor_home",
        "west" : __DIR__"kitchen",
    ]));
    set("objects", ([
        __DIR__"npc/bandit_thief" : 3,
    ]));
    set("map/area", "黑風寨");
    setup();
    replace_program(ROOM);
}
