// /d/blackwind/npc/obj/stone_key.c — 石鑰匙：李洪雲身上，開庭院往小石屋的石門。
// 區域文件見 docs/AREA_BLACKWIND.md。

inherit ITEM;

void create()
{
    set_name("石鑰匙", ({ "stone key", "key" }));
    set_weight(120);
    if( clonep() )
        set_default_object(__FILE__);
    else {
        set("unit", "把");
        set("long", "一把用青石磨成的鑰匙﹐沉甸甸的﹐齒紋刻得十分細緻﹐不知道是開哪裡的鎖。\n");
        set("value", 10);
        set("lock", "blackwind_stone_door");   // 開庭院的石門（d/blackwind/courtyard.c）
    }
}
