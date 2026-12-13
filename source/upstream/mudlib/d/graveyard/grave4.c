// /d/graveyard/grave4.c — 亂葬崗（J2）。房間敘述：使用者提供原文（2026-12-13）。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "亂葬崗");
    set("long", @LONG
這裡是亂葬崗中的一條小路﹐路旁有幾株矮樹﹐東邊是一個突起的
大土墳﹐往北是一片亂石坡﹐土墳的數量更多﹐小路往西邊跟東南方延
伸。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "west" : __DIR__"grave5",
        "southeast" : __DIR__"grave2",
    ]));
    set("map/area", "亂葬崗");
    setup();
    replace_program(ROOM);
}
