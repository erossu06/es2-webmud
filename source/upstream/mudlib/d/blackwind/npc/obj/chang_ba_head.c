// /d/blackwind/npc/obj/chang_ba_head.c — 張霸的人頭：張霸被玩家打死時留下（使用者指示，2026-12-13）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <ansi.h>

inherit ITEM;

void create()
{
    set_name(HIR "張霸的人頭" NOR, ({ "head of chang ba", "head" }));
    set_weight(4000);
    if( clonep() )
        set_default_object(__FILE__);
    else {
        set("unit", "顆");
        set("long", "黑風寨五頭目張霸的首級﹐雙眼圓睜﹐臉上猶帶著幾分不甘。\n");
        set("value", 1);
    }
}
