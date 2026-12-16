// /d/goat/npc/obj/goat_tally.c — 野羊山腰牌。野羊山探子（d/goat/npc/scout.c）身上帶著；
// 在山寨大門前 show 它就會開門（d/goat/gate.c，使用者定案，2026-12-16）。

inherit ITEM;

void create()
{
    set_name("野羊山腰牌", ({ "goat tally", "tally" }));
    set_weight(100);
    if( !clonep() ) {
        set("unit", "塊");
        set("value", 100);
        set("long", "一塊巴掌大的黑木腰牌﹐正面烙著一顆彎角的羊頭﹐背面刻著「野羊山」三個歪歪扭扭的字﹐邊角被手汗磨得油亮。\n");
        set("goat_tally", 1);
    }
    setup();
}
