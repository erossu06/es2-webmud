// /d/blackwind/npc/yellow_sparrow.c — 黑風山寨的野獸：小黃雀（森林小徑）。野獸強度 1，不主動攻擊。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("小黃雀", ({ "yellow sparrow", "sparrow" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一隻羽毛嫩黃的小雀鳥，在枝椏間跳來跳去，啁啾個不停，人一走近便撲稜稜地飛開。
LONG
    );
    set("unit", "隻");
    set("beast_actions", ({
        ([ "action": "$N撲著翅膀，往$n的$l啄去", "damage_type": "啄傷" ]),
        ([ "action": "$N在$n頭頂打轉，用爪子抓向$n的$l", "damage_type": "抓傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(1);
    setup();
}
