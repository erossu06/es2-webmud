// /d/blackwind/npc/obj/boar_stew.c — 紅燒山豬肉。黑風寨老廚子王品賣（2026-12-14，docs/AREA_BLACKWIND.md）。

inherit COMBINED_ITEM;
inherit F_FOOD;

void create()
{
    set_name("紅燒山豬肉", ({ "boar stew", "stew" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "碗");
        set("base_value", 400);
        set("base_weight", 500);
        set("heal_kee", 20);
        set("food_stuff", 100);
        set("long", "一大碗紅燒山豬肉，肉塊燉得酥爛，筷子一夾便化開，濃稠的醬汁裹著八角與桂皮的香氣。\n");
    }
    setup();
}
