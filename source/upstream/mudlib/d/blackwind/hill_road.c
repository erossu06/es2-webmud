// /d/blackwind/hill_road.c — 黑風山寨（黑風山）：小山路。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小山路");
    set("long", @LONG
這裡是一條崎嶇不平的紅土小山路，而且周圍都是白茫茫一片，因為芒草叢生，附近並沒有住家，往山下望去可以隱約看到一間小茶棚，如果走累了，可以去那裡歇歇腳，喝喝茶呢。
LONG
    );
    set("exits", ([
        "south" : __DIR__"forest",
        "northup" : __DIR__"up_path",
    ]));
    set("map/area", "黑風山");
    setup();
    replace_program(ROOM);
}
