// /d/blackwind/npc/obj/lotus_chicken.c — 荷葉燜山雞。黑風寨老廚子王品賣（2026-12-14，docs/AREA_BLACKWIND.md）。

inherit COMBINED_ITEM;
inherit F_FOOD;

void create()
{
    set_name("荷葉燜山雞", ({ "lotus chicken", "chicken" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "包");
        set("base_value", 350);
        set("base_weight", 500);
        set("heal_gin", 10);
        set("heal_kee", 10);
        set("food_stuff", 90);
        set("long", "用荷葉層層包起的一整隻山雞，燜得骨酥肉嫩，打開荷葉便冒出一股清香，雞皮油亮金黃。\n");
    }
    setup();
}
