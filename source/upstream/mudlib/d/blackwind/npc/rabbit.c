// /d/blackwind/npc/rabbit.c — 黑風山寨的野獸：野兔（森林小徑）。野獸強度 1，不主動攻擊。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("野兔", ({ "rabbit" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一隻灰褐色的野兔，豎著兩隻長耳朵四下張望，鼻頭一抽一抽的，稍有動靜就竄進草叢。
LONG
    );
    set("unit", "隻");
    set("beast_actions", ({
        ([ "action": "$N後腿一蹬，往$n的$l踢去", "damage_type": "瘀傷" ]),
        ([ "action": "$N張口往$n的$l咬去", "damage_type": "咬傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(1);
    setup();
}
