// /d/goat/path2.c — 野羊山：山寨。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山寨");
    set("long", @LONG
通道在這裏拐了個彎﹐靠山壁的一側新搭了一座瞭望用的木架﹐木料還泛著白。架下的泥地上有一大片洗不掉的暗紅﹐旁邊胡亂撒了些黃土想要掩蓋﹐卻怎麼也蓋不住那股淡淡的血腥氣。
LONG
    );
    set("outdoors", "goat");
    set("exits", ([
        "north" : __DIR__"hall",
        "west" : __DIR__"hut2",
        "southwest" : __DIR__"path1",
    ]));
    set("objects", ([
        __DIR__"npc/bandit_thug" : 2,
    ]));
    set("map/area", "野羊山");
    setup();
    replace_program(ROOM);
}
