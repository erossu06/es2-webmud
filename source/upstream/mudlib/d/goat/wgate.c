// /d/goat/wgate.c — 野羊山：寨門。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "寨門");
    set("long", @LONG
這是山寨西側的一道小寨門﹐平日不大有人進出﹐門閂上積了一層薄灰。門邊的哨棚空蕩蕩的﹐只剩一張翻倒的板凳﹐地上幾灘深色的痕跡被人草草用土蓋過﹐不知是哪一天留下來的。
LONG
    );
    set("outdoors", "goat");
    set("exits", ([
        "east" : __DIR__"square",
        "west" : __DIR__"wpath1",
    ]));
    set("map/area", "野羊山");
    setup();
    replace_program(ROOM);
}
