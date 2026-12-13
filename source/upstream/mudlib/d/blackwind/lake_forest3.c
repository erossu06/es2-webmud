// /d/blackwind/lake_forest3.c — 黑風山寨（黑森林）：森林中。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
這裏到處又高又密的樹群，幾乎遮去了整片天空，西邊是一個小丘陵，在陰暗的森林中顯得格外的明顯。東南邊隱隱傳來人聲，你仔細的看看樹叢，發現好像可以穿過去。
LONG
    );
    set("exits", ([
        "north" : __DIR__"lake_forest2",
        "west" : __DIR__"knoll",
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
