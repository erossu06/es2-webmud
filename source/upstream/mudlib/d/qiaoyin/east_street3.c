// /d/qiaoyin/east_street3.c — 喬陰縣（R10）。依使用者設計表（2026-10-16）。
// 2026-12-13 照舊站：敘述全文引用舊站，拿掉往正廳的東北出口。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東大街");
    set("long", @LONG
這裡是喬陰縣城的東大街﹐街道兩旁種了許多鳳凰木﹐往北一條小胡同通往城中民宅聚集之處﹐南邊則是一間藥鋪。
LONG
    );
    set("exits", ([
        "west" : __DIR__"east_street2",
        "east" : __DIR__"egate",
        "north" : __DIR__"alley",
        "south" : __DIR__"pharmacy",
    ]));
    set("objects", ([
        __DIR__"npc/girl" : 1,
    ]));
    set("map/area", "喬陰縣");
    setup();
    replace_program(ROOM);
}
