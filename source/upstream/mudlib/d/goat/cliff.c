// /d/goat/cliff.c — 野羊山：山洞峭壁前。敘述：舊站敘述。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山洞峭壁前");
    set("long", @LONG
你現在來到一處山洞前，山洞中隱隱約約似有火光，唯一的山路往南通往山腰，除了山洞，你還發現峭壁上垂下一條粗鐵鍊，沿著鐵鍊的山壁還被人鑿出一個個像是用來落足的小洞，也許身手敏捷的人可以攀附鐵鍊上山。
LONG
    );
    set("outdoors", "goat");
    set("exits", ([
        "up" : __DIR__"cliff_top",
        "south" : __DIR__"wpath2",
    ]));
    set("objects", ([
        __DIR__"npc/huang" : 1,
    ]));
    set("map/area", "野羊山");
    setup();
    replace_program(ROOM);
}
