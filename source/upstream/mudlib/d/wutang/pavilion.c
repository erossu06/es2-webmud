// /d/wutang/pavilion.c — 五堂鎮（F12）。房間敘述依設計表需求擴寫。
// 2026-12-13 使用者指示：敘述改回舊站原文。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "涼亭");
    set("long", @LONG
這是樹林裏的一個竹造小涼亭, 裏邊擺著幾張石椅, 以供來往旅客休憩。
LONG
    );
    set("exits", ([
        "out" : __DIR__"gravel_road_n",
    ]));
    // 楊子陵與冷梅莊二代弟子由碎石路移來（使用者指示 #26，2026-11-03）。
    set("objects", ([
        __DIR__"npc/yang_zlin" : 1,
        "/d/swaylan/lunmay/npc/apprentice" : 1,
    ]));
    set("map/area", "五堂鎮");
    setup();
    replace_program(ROOM);
}
