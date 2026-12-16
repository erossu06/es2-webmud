// /d/goat/smithy.c — 野羊山：鐵匠鋪。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "鐵匠鋪");
    set("long", @LONG
鋪子裏爐火燒得正旺﹐熱氣撲面而來﹐鐵砧旁擱著一排剛淬過火的刀坯﹐刃口青光隱隱。牆上掛滿了打好的刀槍與修補到一半的盔甲﹐野羊山上的人手兵器精良﹐多半便是出自這間鋪子。
LONG
    );
    set("exits", ([
        "south" : __DIR__"hall",
    ]));
    set("objects", ([
        __DIR__"npc/smith_chin" : 1,
    ]));
    set("map/area", "野羊山");
    setup();
    replace_program(ROOM);
}
