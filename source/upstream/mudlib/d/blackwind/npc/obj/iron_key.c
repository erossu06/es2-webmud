// /d/blackwind/npc/obj/iron_key.c — 鐵鑰匙：受傷漢子交給玩家，開地下通道往地牢的鐵門。
// 區域文件見 docs/AREA_BLACKWIND.md。

inherit ITEM;

void create()
{
    set_name("鐵鑰匙", ({ "iron key", "key" }));
    set_weight(60);
    if( clonep() )
        set_default_object(__FILE__);
    else {
        set("unit", "把");
        set("long", "一把生了些鏽的鐵鑰匙﹐柄上沾著乾掉的血跡﹐齒紋粗大﹐看來是用來開某道沉重的鐵門。\n");
        set("value", 10);
        set("lock", "blackwind_dungeon");   // 開地牢鐵門（d/blackwind/passage.c）
    }
}
