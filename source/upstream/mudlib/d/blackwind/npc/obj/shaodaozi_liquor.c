// /d/blackwind/npc/obj/shaodaozi_liquor.c — 燒刀子（酒本身，裝在 shaodaozi.c 的酒壺裡）。

inherit LIQUID_ITEM;
inherit F_DRINK;

void create()
{
    set_name("燒刀子", ({ "shaodaozi", "liquor" }));
    if( !clonep() ) {
        set("long", "高粱釀成的烈酒，酒色清亮，一入喉便像一團火直燒到肚裡。\n");
        set("density", 1);
        set("alcohol", 0.5);
    }
    setup();
    set_volume(1000);
}
