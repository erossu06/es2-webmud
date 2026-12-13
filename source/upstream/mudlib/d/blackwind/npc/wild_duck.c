// /d/blackwind/npc/wild_duck.c — 黑風山寨的野獸：野鴨（沼澤）。野獸強度 1，不主動攻擊。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("野鴨", ({ "wild duck", "duck" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一隻在泥沼水窪裏覓食的野鴨，扁扁的嘴在爛泥中翻來翻去，呱呱叫個不停。
LONG
    );
    set("unit", "隻");
    set("beast_actions", ({
        ([ "action": "$N伸長脖子，往$n的$l啄去", "damage_type": "啄傷" ]),
        ([ "action": "$N拍著翅膀撲向$n的$l", "damage_type": "瘀傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(1);
    setup();
}
