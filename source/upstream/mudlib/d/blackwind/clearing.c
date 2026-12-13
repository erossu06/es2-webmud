// /d/blackwind/clearing.c — 黑風山寨（黑森林）：林間空地。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "林間空地");
    set("long", @LONG
這裏是森林間的一塊空地，你眼前豁然開朗，明亮的陽光照在青青草地上。周遭蟲鳴鳥叫，但是你一走過來，只看到一群鳥振翅飛走，蟲鳴聲也停了。
LONG
    );
    set("exits", ([
        "north" : __DIR__"knoll",
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
