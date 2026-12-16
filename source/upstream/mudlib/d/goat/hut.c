// /d/goat/hut.c — 野羊山：小屋。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小屋");
    set("long", @LONG
小屋破舊不堪﹐屋頂漏了好幾處﹐牆角堆著幾捆早已朽爛的柴枝。地上的灰塵卻被踩出一行行凌亂的腳印﹐樑間的蛛網也給人扯斷了大半﹐門檻邊還沾著未乾的泥土﹐看來這裏並不如外表那樣無人問津。
LONG
    );
    set("exits", ([
        "west" : __DIR__"sroad2",
    ]));
    set("objects", ([
        __DIR__"npc/scout" : 1,
    ]));
    set("map/area", "野羊山");
    setup();
    replace_program(ROOM);
}
