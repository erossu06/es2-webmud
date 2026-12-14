// /d/blackwind/npc/buffalo.c — 黑風山寨的野獸：野牛（湖畔）。野獸強度 4，不主動攻擊。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("野牛", ({ "buffalo" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一頭膘肥體壯的野牛，低著頭在湖邊啃草，彎彎的牛角又粗又長，看來不是好惹的。
LONG
    );
    set("unit", "頭");
    set("beast_actions", ({
        ([ "action": "$N低下頭，挺著牛角往$n的$l頂去", "damage_type": "刺傷" ]),
        ([ "action": "$N前蹄高舉，往$n的$l踩去", "damage_type": "瘀傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(4);
    setup();
}
