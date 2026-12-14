// /d/qiaoyin/west_street3.c — 喬陰縣（H10）。依使用者設計表（2026-10-16）。
// 2026-12-13 使用者指示：敘述改回舊站原文。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西大街");
    set("long", @LONG
這裡是喬陰縣城的西大街，你的北邊是一條鋪著石板路的胡同﹐南邊是一家錢莊﹐街道兩旁種著許多高大的柏樹。
LONG
    );
    set("exits", ([
        "west" : __DIR__"west_street2",
        "east" : __DIR__"west_street4",
        "north" : __DIR__"mid_lane2",
        "south" : __DIR__"bank",
    ]));
    set("map/area", "喬陰縣");
    setup();
    replace_program(ROOM);
}
