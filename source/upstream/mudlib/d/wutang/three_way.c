// /d/wutang/three_way.c — 五堂鎮（N18）。房間敘述依設計表需求擴寫。
// 2026-12-13 照舊站：敘述全文引用舊站「五堂鎮外」，往鯉君渡（木道）改成西南。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "三岔路口");
    set("long", @LONG
這裡是五堂鎮南邊的路口，往北是一條街道通往鎮上，一條頗寬的碎石路往東通往喬陰縣城，往西南沿著田野間的大路則可以通往羿水邊的河港鯉君渡。
LONG
    );
    set("exits", ([
        "north" : __DIR__"south_street2",
        "southwest" : __DIR__"boardwalk_e",
        "southeast" : "/d/qiaoyin/highway",
    ]));
    set("map/area", "五堂鎮");
    setup();
    replace_program(ROOM);
}
