// /d/goat/npc/obj/rime_blade.c — 霜墨。野羊山鐵匠秦老的刀（d/goat/npc/smith_chin.c）。
// 強度比照磨心刀；膽識 +1、傷害力 +10；不是唯一物品（使用者定案，2026-12-16）。
#include <ansi.h>
#include <weapon.h>

inherit F_BLADE;

void create()
{
    set_name("霜墨", ({ "rime dark blade", "blade" }));
    set_weight(8300);
    init_damage(4, 14, 110, 1, "blade");

    if( !clonep() ) {
        set("wield_as", "blade");
        set("unit", "把");
        set("value", 65400);
        set("long", "刀身烏黑如墨﹐刃口卻凝著一線霜白﹐握在手裏隱隱透出一股寒意。\n");
        set("apply_weapon/blade", ([
            "damage": 10,
            "cor": 1,
        ]));
    }
    setup();
}
