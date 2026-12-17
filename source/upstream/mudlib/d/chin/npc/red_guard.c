// /d/chin/npc/red_guard.c — 青邪宮 NPC：青邪宮紅衣衛（Red guard），N40 青邪宮。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/d/chin/npc/chin_base";   // 青邪衛士共用基底：殺了會被青邪尋仇

void create()
{
    seteuid(getuid());
    set_name("青邪宮紅衣衛", ({ "red guard", "guard" }));
    set_race("yenhold");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 21);
    set("long", "一名身穿紅色武道衣的高階護衛，手提深朱闊斧，昂然立在宮門前，一身紅衣在山風裡獵獵作響，是青邪宮的門面。\n");
    set("custom_faction", "fighter.huge");
    set_power("A");
    setup();
    carry_object("/custom/weapon/axe/red_axe")->wield();   // 深朱闊斧
    carry_object("/custom/armor/cloth/red_cloth")->wear();   // 紅色武道衣
}
