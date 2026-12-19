// /d/arena/ring12.c — 武威營擂台（4x4）第 1 排第 2 格（北邊第一排緊挨小看台）。敘述：新寫。
// 擂台沒有出口，只能繳錢由張副將傳上來，打出勝負才離開（使用者指示，2026-12-19）。
// 區域文件見 docs/AREA_ARENA.md；比武流程見 /daemon/misc/arena_d.c。

#include <room.h>

inherit ROOM;

#include "ring.h"

void create()
{
    set("short", "擂台北緣");
    set("long", @LONG
擂台北緣正對著看台，中間隔著一道丈許高的木牆，牆頭插滿削尖的竹片，台上的人想翻也翻不過去。看台上觀戰的人卻瞧得一清二楚，每逢有人出手，叫好聲、噓聲便一陣陣傳來，聽得人熱血沸騰。
LONG
    );
    set("exits", ([
        "south" : __DIR__"ring22",
        "east" : __DIR__"ring13",
        "west" : __DIR__"ring11",
    ]));
    set("map/area", "武威擂台");
    ring_setup();
    setup();
}
