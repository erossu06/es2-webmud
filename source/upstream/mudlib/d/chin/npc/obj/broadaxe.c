// /d/chin/npc/obj/broadaxe.c — 染血的板斧。數值複製自 /obj/area/obj/broadaxe.c，不擲詞綴。
// 被劉尚民託付過的人打死秦朝天時取得；劉尚民只認這把（劉愾之的信任務串，使用者，2026-12-14／12-15）。
// 設計：docs/martial_arts/共通_行雲舞天腳.md。

#include <weapon.h>

inherit F_AXE;

void create()
{
	set_name("染血的板斧", ({ "bloody broadaxe", "broadaxe", "axe" }) );
	set_weight(10000);
	setup_axe(2, 11, 100, 0);

	if( !clonep() ) {
		set("wield_as", ({ "axe", "twohanded axe" }) );
		set("unit", "把");
		set("value", 5000);
		set("rigidity", 25);
		set("long", "一把大面板斧，份量著實沉重，斧刃很長，刃口上還沾著斑斑血跡，看來是剛從秦朝天身上取下來的。\n");
	}
	setup();
}
