// /d/blackwind/npc/wild_goat.c — 黑風山寨的野獸：野山羊（小丘陵）。野獸強度 2，不主動攻擊。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("野山羊", ({ "wild goat", "goat" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一隻長著彎角的野山羊，在丘陵的青草間低頭啃食，蹄子踩在坡上穩穩當當，偶爾咩地叫上一聲。
LONG
    );
    set("unit", "隻");
    set("beast_actions", ({
        ([ "action": "$N低下頭，用彎角往$n的$l撞去", "damage_type": "撞傷" ]),
        ([ "action": "$N後腿一蹬，往$n的$l踢去", "damage_type": "瘀傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(2);
    setup();
}
