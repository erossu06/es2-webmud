// /d/chin/npc/black_guard.c — 青邪宮 NPC：青邪宮黑衣衛（Black guard），N36 青石拱門。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/d/chin/npc/chin_base";   // 青邪衛士共用基底：殺了會被青邪尋仇

void create()
{
    seteuid(getuid());
    set_name("青邪宮黑衣衛", ({ "black guard", "guard" }));
    set_race("yenhold");
    set_class("fighter");
    set_level(40);
    set("gender", "male");
    set("age", 21);
    set("long", "一名身著墨色布衣的青邪宮護衛，雙手握著一根黑鋼杖，杖頭斜斜指地，冷冷打量著每一個從拱門下經過的人。\n");
    set("custom_faction", "fighter.huge");
    set_power("A");
    setup();
    carry_object("/custom/weapon/staff/black_iron_staff")->wield();   // 黑鋼杖（雙手）
    carry_object("/custom/armor/cloth/black_cloth")->wear();   // 墨色布衣
}
