// /d/blackwind/forest.c — 黑風山寨（黑風山）：森林。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林");
    set("long", @LONG
這裡已經進入樹木比較茂盛的地方了，平常甚少人會來到這裡，除非是為了打獵，這裡霧氣愈來愈濃，只能看見眼前幾尺的地方，而且因為枝葉茂密，陽光只能靠著些許的細縫方能射入。
LONG
    );
    set("exits", ([
        "south" : __DIR__"forest_path",
        "north" : __DIR__"hill_road",
        "east" : __DIR__"mist_wood2",
    ]));
    set("objects", ([
        __DIR__"npc/wild_tiger" : 1,
    ]));
    set("map/area", "黑風山");
    setup();
    replace_program(ROOM);
}
