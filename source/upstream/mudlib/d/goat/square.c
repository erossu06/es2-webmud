// /d/goat/square.c — 野羊山：廣場。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "廣場");
    set("long", @LONG
寨中央的廣場頗為寬敞﹐兵器架上刀槍擺得整整齊齊﹐乍看之下頗有幾分氣派。細看卻見刀刃上積了鏽﹐架子底下躺著幾個空酒罈﹐山賊三三兩兩地閒晃﹐吆喝聲裏透著懶散﹐只是人人腰間的刀都比從前握得緊了些。
LONG
    );
    set("outdoors", "goat");
    set("exits", ([
        "east" : __DIR__"hall",
        "west" : __DIR__"wgate",
        "south" : __DIR__"hut2",
    ]));
    set("objects", ([
        __DIR__"npc/bandit_thug" : 3,
    ]));
    set("map/area", "野羊山");
    setup();
    replace_program(ROOM);
}
