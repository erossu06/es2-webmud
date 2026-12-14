// /d/qiaoyin/west_street2.c — 喬陰縣（F10）。依使用者設計表（2026-10-16）。
// 2026-12-13 使用者指示：敘述改回舊站原文。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西大街");
    set("long", @LONG
這裡是喬陰縣城的西大街，北邊一棟高大華麗的大宅院，便是喬陰縣城的首富張員外的府邸﹐南邊是一家酒樓﹐大街往西不遠處可以望見縣府衙門的大門。
LONG
    );
    set("exits", ([
        "west" : __DIR__"west_street1",
        "east" : __DIR__"west_street3",
    ]));
    set("objects", ([
        "/d/qiaoyin/npc/chaxigol" : 1,
    ]));
    set("map/area", "喬陰縣");
    setup();
    replace_program(ROOM);
}
