// /d/blackwind/npc/obj/shaodaozi.c — 燒刀子：一壺烈酒，黑風寨老廚子王品賣（2026-12-14，docs/AREA_BLACKWIND.md）。
// 寫法照 d/swaylan/npc/obj/white_wine.c；買到時裝 1 公升燒刀子。

inherit CONTAINER_ITEM;

#define POT_CAPACITY 1000

void create()
{
    seteuid(getuid());
    set_name("燒刀子", ({ "shaodaozi", "wine", "pot" }));
    set_weight(400);
    set_max_encumbrance(POT_CAPACITY);
    set("liquid_container", 1);
    if( !clonep() ) {
        set("unit", "壺");
        set("value", 300);
        set("long", "一只粗陶酒壺，壺口用油紙紮緊，還沒打開便聞得到一股嗆鼻的酒氣。\n");
    }
    setup();
    if( clonep() ) {
        object w = new("/d/blackwind/npc/obj/shaodaozi_liquor");
        w->set_volume(POT_CAPACITY);
        w->move(this_object());
    }
}
