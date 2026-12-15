// /d/chin/npc/obj/broadaxe.c — 秦朝天的板斧。複製自 /obj/area/obj/broadaxe.c，不擲詞綴。
// 任務記號 chin/kaizhi_axe：秦朝天死的時候才加在他身上這把斧頭（偷來的沒有記號，使用者，2026-12-15）；
// 帶記號的交給劉尚民就能進驛馬車內見劉愾之（劉愾之的信任務串，使用者，2026-12-14）。
// 設計：docs/martial_arts/共通_行雲舞天腳.md。

#include <weapon.h>

inherit F_AXE;

void create()
{
	set_name("板斧", ({ "broadaxe", "axe" }) );
	set_weight(10000);
	setup_axe(2, 11, 100, 0);

	if( !clonep() ) {
		set("wield_as", ({ "axe", "twohanded axe" }) );
		set("unit", "把");
		set("value", 5000);
		set("rigidity", 25);
		set("long", "一把大面板斧，份量著實沉重，不過板斧的斧刃很長，是相當厲害的兵刃。\n");
	}
	setup();
}

// NPC 帶著時不另外強化。
void varify_template(object owner) { }
