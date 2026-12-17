// /d/blackwind/npc/hall_guard.c — 黑風山寨 NPC：黑風護衛（黑風寨大廳）。
// 區域文件見 docs/AREA_BLACKWIND.md。

inherit "/custom/legacy_npc/legacy_npc";
inherit "/feature/npc/outlaw.c";   // 土匪檔：殺死的軍人得到戰場功勳

void create()
{
    seteuid(getuid());
    set_name("黑風護衛", ({ "hall guard", "guard" }));
    set_race("human");
    set_class("fighter");
    set_level(35);
    set("gender", "male");
    set("age", 33);
    set("long", @LONG
一個貼身守衛大廳的黑風護衛，虎背熊腰，一身黑衣勁裝，鋼刀寒光閃閃，寸步不離地守在虎皮座位旁。
LONG
    );
    set("attitude", "aggressive");   // 看到玩家就下殺手
    set_skill("blade", 70);
    set_skill("dodge", 60);
    set_skill("parry", 60);
    set_power("B");
    setup();
    carry_object("/d/npc/obj/steelblade")->wield();
    carry_object("/d/npc/obj/cowhide_vest")->wear();
}
