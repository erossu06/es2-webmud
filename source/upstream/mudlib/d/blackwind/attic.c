// /d/blackwind/attic.c — 黑風山寨（黑風寨）：閣樓（武器室樓上）。敘述：新寫（使用者確認，2026-12-14）。
// 蕭夫人住在這裡。區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "閣樓");
    set("long", @LONG
閣樓的屋頂壓得極低，一抬頭便碰得到樑木。四壁收拾得一塵不染，牆角擺著一面銅鏡與一只妝奩，旁邊木架上卻並排插著十來柄薄刃短刺，刃口磨得隱隱發藍。窗紙上破了一個小孔，正對著寨中的老榕道，看來住在這裡的人，從來不曾真正放下戒心。
LONG
    );
    set("exits", ([
        "down" : __DIR__"weapon_room",
    ]));
    set("objects", ([
        __DIR__"npc/wife_hsiao" : 1,
    ]));
    set("map/area", "黑風寨");
    set("map/layer", "二樓");
    setup();
    replace_program(ROOM);
}
