// /d/graveyard/grave2.c — 亂葬崗（N6）。房間敘述：使用者提供原文（2026-12-13）。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "亂葬崗");
    set("long", @LONG
這裡是亂葬崗中的小路﹐往北是一個較大的土堆﹐周圍零零落落地
長了許多雜草﹐小路往西北方與東方延伸。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "east" : __DIR__"grave1",
        "northwest" : __DIR__"grave4",
    ]));
    set("objects", ([
        "/d/npc/wild_dog" : 1,
    ]));
    set("map/area", "亂葬崗");
    setup();
    replace_program(ROOM);
}
