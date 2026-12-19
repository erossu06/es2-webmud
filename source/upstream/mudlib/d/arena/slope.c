// /d/arena/slope.c — 武威營擂台：看台坡下。敘述：新寫（使用者確認，2026-12-19）。
// 區域文件見 docs/AREA_ARENA.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "看台坡下");
    set("long", @LONG
小路到這裡豁然開朗，眼前是一片平整的空地，南邊緩坡上搭著一座木造看台，坡頂插著幾面大旗，旗上繡著斗大的「武」字。看台後方不時傳來兵刃交擊與喝采叫好的聲音，看來擂台上正打得熱鬧。
LONG
    );
    set("exits", ([
        "west" : __DIR__"path",
        "southup" : __DIR__"stand",
    ]));
    set("map/area", "喬陰東郊");
    setup();
    replace_program(ROOM);
}
