// /d/blackwind/obj/gold_seal.c — 印鑑：西廂房黃金寶盒裏的征西大將軍官印，交給地牢的神將。
// 區域文件見 docs/AREA_BLACKWIND.md。

inherit ITEM;

void create()
{
    set_name("印鑑", ({ "gold seal", "seal" }));
    set_weight(300);
    if( clonep() )
        set_default_object(__FILE__);
    else {
        set("unit", "個");
        set("long", "一個用黃色絲布裝飾著的印鑑﹐印紐雕成一頭猛虎﹐底下刻著「征西大將軍印」幾個篆字。\n");
        set("value", 10);
    }
}
