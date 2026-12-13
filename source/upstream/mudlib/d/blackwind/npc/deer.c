// /d/blackwind/npc/deer.c — 黑風山寨的野獸：花鹿（湖畔）。野獸強度 2，不主動攻擊。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("花鹿", ({ "deer" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一頭身上綴滿白點的花鹿，在草地上悠閒地踱步，耳朵不時轉動，一聽見腳步聲便警覺地抬起頭。
LONG
    );
    set("unit", "頭");
    set("beast_actions", ({
        ([ "action": "$N低頭用角往$n的$l頂去", "damage_type": "刺傷" ]),
        ([ "action": "$N後蹄一揚，往$n的$l踢去", "damage_type": "瘀傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(2);
    setup();
}
