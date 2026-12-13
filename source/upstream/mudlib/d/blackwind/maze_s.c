// /d/blackwind/maze_s.c — 黑風山寨（黑森林）：森林中。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
林子在這裡稍稍透了點光﹐南邊樹梢間隱約映著湖水的波光﹐北邊卻又是一片陰森森的密林﹐越往裏越暗。地上的落葉積得很厚﹐一腳踩下去便陷到腳踝﹐濕冷的霉味撲鼻而來。
LONG
    );
    set("exits", ([
        "north" : __DIR__"maze2",
        "south" : __DIR__"lake_forest2",
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
