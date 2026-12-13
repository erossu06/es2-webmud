// /d/graveyard/grave1.c — 亂葬崗（P6）。房間敘述：使用者提供原文（2026-12-13）。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "亂葬崗");
    set("long", @LONG
你現在來到一處滿佈亂石的山谷﹐一條小路蜿蜒地穿過谷地中坡度
並不甚陡的斜坡﹐谷地的亂石間突起一個個的土墳﹐原來這裡是數百年
前中陽侯和奐族亂軍的勇士禳布大戰的古戰場﹐後來傳說有戰死的冤魂
出沒﹐常有落單的旅客莫名其妙地被發現死在這裡﹐後來竟成了一處亂
葬崗。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "west" : __DIR__"grave2",
        "southeast" : "/d/snow/wgate",
    ]));
    set("map/area", "亂葬崗");
    setup();
    replace_program(ROOM);
}
