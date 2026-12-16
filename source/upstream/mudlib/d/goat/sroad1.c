// /d/goat/sroad1.c — 野羊山：泥土路。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "泥土路");
    set("long", @LONG
雪亭鎮北邊的山路到這裏換成了一條泥土路﹐路面被車輪與獸蹄踩得坑坑窪窪﹐兩旁的芒草長得比人還高。往北望去﹐一座山頭孤零零地聳在那兒﹐山勢起伏﹐遠看倒像一頭低頭吃草的山羊。
LONG
    );
    set("outdoors", "goat");
    set("exits", ([
        "north" : __DIR__"sroad2",
        "south" : "/d/snow/ngate",
    ]));
    set("map/area", "野羊山");
    setup();
    replace_program(ROOM);
}
