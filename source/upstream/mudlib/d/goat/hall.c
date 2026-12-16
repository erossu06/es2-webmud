// /d/goat/hall.c — 野羊山：聚義堂。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "聚義堂");
    set("long", @LONG
聚義堂是寨裏頭目們商議大事的所在﹐堂上擺著一張鋪了虎皮的大交椅﹐兩旁各排著幾張條凳。牆上掛著一幅潦草的山下地圖﹐村落與官道都用硃砂圈了起來﹐打家劫舍、分贓議價﹐全在這一間屋子裏定奪。
LONG
    );
    set("exits", ([
        "north" : __DIR__"smithy",
        "west" : __DIR__"square",
        "south" : __DIR__"path2",
    ]));
    set("objects", ([
        __DIR__"npc/rough_bandit" : 3,
    ]));
    set("map/area", "野羊山");
    setup();
    replace_program(ROOM);
}
