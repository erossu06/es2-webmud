// /d/blackwind/npc/marmot.c — 黑風山寨的野獸：土撥鼠（森林中）。野獸強度 1，不主動攻擊。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("土撥鼠", ({ "marmot" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一隻胖嘟嘟的土撥鼠，蹲在土洞口東張西望，兩隻前爪捧在胸前，一見人來就鑽回洞裏。
LONG
    );
    set("unit", "隻");
    set("beast_actions", ({
        ([ "action": "$N齜著門牙，往$n的$l咬去", "damage_type": "咬傷" ]),
        ([ "action": "$N用前爪往$n的$l抓去", "damage_type": "抓傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(1);
    setup();
}
