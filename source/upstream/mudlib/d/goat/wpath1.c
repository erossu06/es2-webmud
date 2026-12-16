// /d/goat/wpath1.c — 野羊山：小路。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小路");
    set("long", @LONG
出了寨門﹐一條小路沿著山腰蜿蜒而去﹐路面狹窄﹐一邊是陡坡﹐一邊是密密的灌木。路上少有人跡﹐偶爾可見幾枚淺淺的腳印﹐步幅極小﹐落點極輕﹐不像是寨裏那些粗手大腳的漢子留下的。
LONG
    );
    set("outdoors", "goat");
    set("exits", ([
        "east" : __DIR__"wgate",
        "northwest" : __DIR__"wpath2",
    ]));
    set("map/area", "野羊山");
    setup();
    replace_program(ROOM);
}
