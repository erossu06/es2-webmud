// /d/arena/ring34.c — 武威營擂台（4x4）第 3 排第 4 格（北邊第一排緊挨小看台）。敘述：新寫。
// 擂台沒有出口，只能繳錢由張副將傳上來，打出勝負才離開（使用者指示，2026-12-19）。
// 區域文件見 docs/AREA_ARENA.md；比武流程見 /daemon/misc/arena_d.c。

#include <room.h>

inherit ROOM;

#include "ring.h"

void create()
{
    set("short", "擂台東緣");
    set("long", @LONG
擂台東緣的木欄有幾根欄柱歪向外頭，像是被人狠狠撞過，用麻繩草草綁住了事。欄外是一道長滿野草的斜坡，坡底亂石嶙峋，真要被人一掌打出台外，只怕不是摔一跤就能了事。
LONG
    );
    set("exits", ([
        "north" : __DIR__"ring24",
        "south" : __DIR__"ring44",
        "west" : __DIR__"ring33",
    ]));
    set("map/area", "武威擂台");
    ring_setup();
    setup();
}
