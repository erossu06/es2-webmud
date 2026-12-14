// /d/blackwind/forest_e2.c — 黑風山寨（黑森林）：森林中。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
四周盡是合抱粗的古木﹐枝葉在頭頂交織成一片﹐透下來的光線斑斑駁駁。林間有野獸踩出的小徑﹐彎彎曲曲地往北延伸﹐空氣裏滿是潮濕的腐葉氣味。偶爾有隻松鼠從樹幹間竄過﹐抖落一陣細碎的枯葉。
LONG
    );
    set("exits", ([
        "south" : __DIR__"forest_e1",
        "north" : __DIR__"forest_e3",
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
