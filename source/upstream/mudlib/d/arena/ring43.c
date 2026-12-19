// /d/arena/ring43.c — 武威營擂台（4x4）第 4 排第 3 格（北邊第一排緊挨小看台）。敘述：新寫。
// 擂台沒有出口，只能繳錢由張副將傳上來，打出勝負才離開（使用者指示，2026-12-19）。
// 區域文件見 docs/AREA_ARENA.md；比武流程見 /daemon/misc/arena_d.c。

#include <room.h>

inherit ROOM;

#include "ring.h"

void create()
{
    set("short", "擂台南緣");
    set("long", @LONG
擂台南緣的木欄外是一片樹林，林梢高過台面，把外頭的視線擋得嚴實。台板被人來回踩踏，磨得光滑發亮，接縫處卡著幾片斷裂的兵刃碎屑，看得出曾有人在這裡拚得兩敗俱傷。
LONG
    );
    set("exits", ([
        "north" : __DIR__"ring33",
        "east" : __DIR__"ring44",
        "west" : __DIR__"ring42",
    ]));
    set("map/area", "武威擂台");
    ring_setup();
    setup();
}
