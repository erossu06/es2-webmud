// /d/chin/npc/obj/broadaxe.c — 秦朝天的板斧。複製自 /obj/area/obj/broadaxe.c，不擲詞綴。
// 帶著任務記號 chin/kaizhi_axe：交給劉尚民就能進驛馬車內見劉愾之（劉愾之的信任務串，使用者，2026-12-14）。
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
	set("chin/kaizhi_axe", 1);   // 任務記號：劉尚民收斧頭時檢查
	setup();
}

// NPC 帶著時不另外強化。
void varify_template(object owner) { }
