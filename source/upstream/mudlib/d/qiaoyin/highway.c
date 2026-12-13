// /d/qiaoyin/highway.c — 喬陰縣（B4）。依使用者設計表（2026-10-16）。
// 2026-12-13 使用者指示：敘述改回舊站原文。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "官道");
    set("long", @LONG
這裡是喬陰縣城西門外，高大的城門就在你的東邊。往西北一條碎石路可以通往五堂鎮。
LONG
    );
    set("exits", ([
        "northwest" : "/d/wutang/three_way",
        "east" : __DIR__"wgate",
    ]));
    set("map/area", "喬陰縣");
    setup();
    replace_program(ROOM);
}
