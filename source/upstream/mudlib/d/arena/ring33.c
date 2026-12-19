// /d/arena/ring33.c — 武威營擂台（4x4）第 3 排第 3 格（北邊第一排緊挨小看台）。敘述：新寫。
// 擂台沒有出口，只能繳錢由張副將傳上來，打出勝負才離開（使用者指示，2026-12-19）。
// 區域文件見 docs/AREA_ARENA.md；比武流程見 /daemon/misc/arena_d.c。

#include <room.h>

inherit ROOM;

#include "ring.h"

void create()
{
    set("short", "擂台中央");
    set("long", @LONG
這裡是擂台正中偏東南的地方，四下空曠，沒有半點遮蔽，往哪邊看都只有平整的木板與遠處的欄杆。台板中央用硃砂畫著一個大圈，紅漆早已被踩得模糊不清，只剩圈心一點還看得出顏色。
LONG
    );
    set("exits", ([
        "north" : __DIR__"ring23",
        "south" : __DIR__"ring43",
        "east" : __DIR__"ring34",
        "west" : __DIR__"ring32",
    ]));
    set("map/area", "武威擂台");
    ring_setup();
    setup();
}
