// /d/graveyard/grave6.c — 亂葬崗（F4）。房間敘述：使用者提供原文（2026-12-13）。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "亂葬崗");
    set("long", @LONG
這裡是亂葬崗中的一條小路﹐北邊一座大土丘旁有一間小祠﹐小路
往東北與南邊延伸﹐路旁長滿雜草﹐雜草間突起一堆堆的土墳。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "northeast" : __DIR__"grave5",
        "south" : __DIR__"grave9",
    ]));
    set("map/area", "亂葬崗");
    setup();
    replace_program(ROOM);
}
