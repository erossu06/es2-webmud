// /d/wutang/boardwalk_e.c — 五堂鎮（L18）。房間敘述依設計表需求擴寫。
// 2026-12-13 三岔路口改在東北（照舊站），出口與敘述的方向跟著改；往鯉君渡一路也改成西南（使用者指示，同日）。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "木道");
    set("long", @LONG
木板步道的東段，木板已經有些老舊，縫隙間長出了青苔。往北是一片放牧著綿羊的草原，常能聽見羊群咩咩的叫聲，往東北接到三岔路口，往西南則通往鯉君渡，渡口那頭不時傳來船夫的吆喝聲。
LONG
    );
    set("exits", ([
        "southwest" : __DIR__"boardwalk_w",
        "northeast" : __DIR__"three_way",
        "north" : __DIR__"grass_se",
    ]));
    set("map/area", "五堂鎮");
    setup();
    replace_program(ROOM);
}
