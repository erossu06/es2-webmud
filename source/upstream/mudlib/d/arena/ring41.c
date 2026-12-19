// /d/arena/ring41.c — 武威營擂台（4x4）第 4 排第 1 格（北邊第一排緊挨小看台）。敘述：新寫。
// 擂台沒有出口，只能繳錢由張副將傳上來，打出勝負才離開（使用者指示，2026-12-19）。
// 區域文件見 docs/AREA_ARENA.md；比武流程見 /daemon/misc/arena_d.c。

#include <room.h>

inherit ROOM;

#include "ring.h"

void create()
{
    set("short", "擂台西南角");
    set("long", @LONG
這裡是擂台的西南角，腳下鋪著厚實的松木板，踩上去咚咚作響。台邊圍著一圈齊腰高的木欄，欄柱上纏著褪色的紅綢，木板上刀痕劍痕交錯，深淺不一，有幾處還留著洗不掉的暗紅血漬。
LONG
    );
    set("exits", ([
        "north" : __DIR__"ring31",
        "east" : __DIR__"ring42",
    ]));
    set("map/area", "武威擂台");
    ring_setup();
    setup();
}
