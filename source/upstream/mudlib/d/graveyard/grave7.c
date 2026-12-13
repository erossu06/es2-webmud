// /d/graveyard/grave7.c — 亂葬崗（F8）。房間敘述：使用者提供原文（2026-12-13）。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "破敗石亭");
    set("long", @LONG
這裡是亂葬崗上的一處破石亭﹐原來的屋頂已經塌了一半﹐四根柱
子只剩兩根立著﹐南邊有許多奇怪的土堆﹐每堆土堆上都長著一株矮小
的怪樹﹐一條小路從亭子北邊彎過往西邊而去。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "north" : __DIR__"grave9",
        "west" : __DIR__"grave8",
    ]));
    set("objects", ([
        __DIR__"npc/old_bonze" : 1,
        __DIR__"npc/young_bonze" : 1,
    ]));
    set("map/area", "亂葬崗");
    setup();
    replace_program(ROOM);
}
