// /d/blackwind/mist_wood2.c — 黑風山寨（黑風山）：森林。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林");
    set("long", @LONG
這裡的霧比林外更濃﹐伸手幾乎看不見五指﹐只聽得見水珠從葉尖滴落的聲音。濕漉漉的樹幹上長滿了青苔﹐腳下盤根錯節﹐一不小心就會被絆個踉蹌。四下一片死寂﹐連鳥叫聲都聽不見。
LONG
    );
    set("exits", ([
        "west" : __DIR__"forest",
    ]));
    set("map/area", "黑風山");
    setup();
    replace_program(ROOM);
}
