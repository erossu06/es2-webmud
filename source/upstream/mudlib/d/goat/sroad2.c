// /d/goat/sroad2.c — 野羊山：野羊山。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "野羊山");
    set("long", @LONG
野羊山因山形酷似一頭山羊而得名﹐近幾年卻被一夥山賊佔了去。起初山下的居民連進山都不敢﹐只在山腳撿些柴枝﹐後來膽子漸漸大了﹐才陸續有人上山打獵。路旁有一座小屋﹐門板歪斜﹐看來已經廢棄很久了。
LONG
    );
    set("outdoors", "goat");
    set("exits", ([
        "north" : __DIR__"gate",
        "east" : __DIR__"hut",
        "south" : __DIR__"sroad1",
    ]));
    set("map/area", "野羊山");
    setup();
    replace_program(ROOM);
}
