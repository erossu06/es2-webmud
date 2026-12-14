// /d/blackwind/npc/macaque.c — 黑風山寨的野獸：獼猴（沼澤北邊的森林中）。野獸強度 2，不主動攻擊。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("獼猴", ({ "macaque", "monkey" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一隻灰褐色的獼猴，蹲在樹根上抓耳撓腮，一雙圓眼骨碌碌地打量著你，稍一走近就吱吱叫著竄上樹梢。
LONG
    );
    set("unit", "隻");
    set("beast_actions", ({
        ([ "action": "$N吱吱一叫，伸爪往$n的$l抓去", "damage_type": "抓傷" ]),
        ([ "action": "$N撲到$n身上，往$n的$l咬去", "damage_type": "咬傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(2);
    setup();
}
