// /d/blackwind/npc/wild_horse.c — 黑風山寨的野獸：野馬（湖邊森林）。野獸強度 4，不主動攻擊。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("野馬", ({ "wild horse", "horse" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一匹在湖邊林間吃草的野馬，鬃毛油亮，身形矯健，一有人靠近便甩著尾巴小跑開去。
LONG
    );
    set("unit", "匹");
    set("beast_actions", ({
        ([ "action": "$N人立而起，前蹄往$n的$l踏去", "damage_type": "瘀傷" ]),
        ([ "action": "$N後腿一揚，往$n的$l踢去", "damage_type": "瘀傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(4);
    setup();
}
