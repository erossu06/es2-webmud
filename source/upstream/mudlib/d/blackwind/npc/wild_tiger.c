// /d/blackwind/npc/wild_tiger.c — 黑風山寨的野獸：老虎（森林）。野獸強度 7，見人就撲。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>

// 看到玩家就撲上來。
void init()
{
    object ob = this_player();

    ::init();
    if( objectp(ob) && userp(ob) && living(this_object()) && !is_fighting(ob)
    &&  environment() && !environment()->query("no_fight") && visible(ob) )
        kill_ob(ob);
}

void create()
{
    seteuid(getuid());
    set_name("老虎", ({ "wild tiger", "tiger" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一頭斑紋斑斕的猛虎，在濃霧裏悄無聲息地踱著步，一雙金黃的眼睛死盯著你，喉間滾著低沉的咆哮。
LONG
    );
    set("unit", "頭");
    set("beast_actions", ({
        ([ "action": "$N一聲咆哮，飛身撲向$n，利爪往$n的$l抓去", "damage_type": "抓傷" ]),
        ([ "action": "$N張開血盆大口，往$n的$l咬去", "damage_type": "咬傷" ]),
        ([ "action": "$N虎尾一剪，掃向$n的$l", "damage_type": "瘀傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(7);
    setup();
}
