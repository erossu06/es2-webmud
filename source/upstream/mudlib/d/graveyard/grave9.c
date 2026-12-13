// /d/graveyard/grave9.c — 亂葬崗（F6）。新增房間，敘述：使用者提供原文（2026-12-13）。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "亂葬崗");
    set("long", @LONG
這裡是亂葬崗中的一條小路﹐你的南邊有一處破敗的石亭﹐小路往
北邊與西南邊延伸﹐石亭後面散佈著許多較大的土堆﹐每堆土堆上都長
著一株矮小怪樹。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "north" : __DIR__"grave6",
        "south" : __DIR__"grave7",
        "southwest" : __DIR__"grave8",
    ]));
    set("map/area", "亂葬崗");
    setup();
    replace_program(ROOM);
}
