// /d/taiyi/gate.c — 太乙觀觀門（N76）。房間敘述：設計表原文（統一全形標點）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "太乙觀觀門");
    set("long", @LONG
抬頭一望，上面有一塊木匾，寫著「太乙觀」三個大字，筆走龍蛇，蒼勁有力，是太乙觀開山祖師留下的真跡。觀門是用桃木作成，上面貼著兩道符咒，觀門前有兩隻石獅子，一左一右蹲在道觀的兩旁，虎虎生風，令人望而卻步。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "north" : __DIR__"courtyard",
        "southeast" : "/d/graveyard/grave10",
    ]));
    set("objects", ([
        __DIR__"npc/young_taoist" : 2,
        "/d/npc/stone_lion" : 2,
    ]));
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
