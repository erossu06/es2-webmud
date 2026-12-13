// /d/blackwind/npc/green_snake.c — 黑風山寨的野獸：青竹絲（泥土小徑）。野獸強度 3，不主動攻擊。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("青竹絲", ({ "green snake", "snake" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一條通體翠綠的小蛇，盤在蕨葉底下，幾乎和草色融成一片，只有細細的紅信子不時吐出來。
LONG
    );
    set("unit", "條");
    set("beast_actions", ({
        ([ "action": "$N身子一弓，閃電般往$n的$l咬去", "damage_type": "咬傷" ]),
        ([ "action": "$N尾巴一甩，抽向$n的$l", "damage_type": "瘀傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(3);
    setup();
}
