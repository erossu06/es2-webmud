// /d/blackwind/obj/stone_buddha.c — 石佛：庭院裡的擺設（舊站紀錄有它，作用不明，先只能看）。
// 區域文件見 docs/AREA_BLACKWIND.md。

inherit ITEM;

void create()
{
    set_name("石佛", ({ "stone buddha", "buddha" }));
    set_weight(200000);
    set("unit", "尊");
    set("long", "一尊半人高的石佛﹐盤膝趺坐﹐雙手結印﹐面容慈和﹐身上卻落滿了青苔﹐看來許久沒人照料了。\n");
    set("no_get", "石佛重得很﹐你根本搬不動。\n");
    set("value", 0);
}
