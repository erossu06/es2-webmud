// /d/blackwind/weapon_room.c — 黑風山寨（黑風寨）：武器室。敘述：舊站敘述（逗號改全形）。
// 武術教頭蕭秋山在這裡，樓上閣樓住著蕭夫人（使用者指示，2026-12-14）。區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "武器室");
    set("long", @LONG
這裡是一間武器室，牆上掛著各式各樣的武器，都是一些常見的兵器，房子中間有個方桌，還有一小樓梯通往閣樓。
LONG
    );
    set("exits", ([
        "west" : __DIR__"banyan1",
        "up" : __DIR__"attic",
    ]));
    set("objects", ([
        __DIR__"npc/hsiao_chu_san" : 1,
    ]));
    set("map/area", "黑風寨");
    setup();
    replace_program(ROOM);
}
