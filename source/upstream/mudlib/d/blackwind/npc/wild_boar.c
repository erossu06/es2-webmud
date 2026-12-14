// /d/blackwind/npc/wild_boar.c — 黑風山寨的野獸：野豬（森林（霧林））。野獸強度 5，不主動攻擊。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("野豬", ({ "wild boar", "boar" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一頭黑褐色的野豬，鬃毛又粗又硬，兩根獠牙從嘴邊翻出來，正用長鼻子在霧裏的泥地上拱來拱去。
LONG
    );
    set("unit", "頭");
    set("beast_actions", ({
        ([ "action": "$N低頭猛衝，用獠牙往$n的$l挑去", "damage_type": "刺傷" ]),
        ([ "action": "$N橫身一撞，往$n的$l頂去", "damage_type": "撞傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(5);
    setup();
}
