// /d/blackwind/forest_e3.c — 黑風山寨（黑森林）：森林中。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
越往裏走﹐林子越是幽深﹐連鳥叫聲也稀了。腳下的土地微微往上隆起﹐西北方的樹梢間隱約透出一片灰黑的山壁﹐看來已經走到山腳下了。四周靜得只聽得見腳下踩斷枯枝的聲響。
LONG
    );
    set("exits", ([
        "south" : __DIR__"forest_e2",
        "northwest" : __DIR__"rock_pile",
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
