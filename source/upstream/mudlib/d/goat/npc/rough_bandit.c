// /d/goat/npc/rough_bandit.c — 野羊山寨裡的山賊（數值沿用李家村事件的同名山賊 /d/lee/npc/rough_bandit.c）。
// 待在原地不走動，看到玩家就主動出手（使用者定案，2026-12-16，docs/AREA_GOAT.md）。

inherit "/custom/legacy_npc/legacy_npc";
inherit "/feature/npc/outlaw.c";   // 土匪檔：殺死的軍人得到戰場功勳

void create()
{
    seteuid(getuid());
    set_name("野羊山捍匪", ({ "rough bandit", "bandit" }));
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 31);
    set("long",
        "一個身上帶著幾道舊疤的悍匪，一手提羊頭刀、一手握羊角刀，眼神兇惡，出手毫不留情。\n");
    set_skill("rough-blade", 100);
    map_skill("blade", "rough-blade");
    map_skill("secondhand blade", "rough-blade");
    map_skill("parry", "rough-blade");
    set("attitude", "aggressive");   // 看到玩家就下殺手（不設 legacy_patrol，所以不走動）
    set_power("A");
    setup();
    carry_object("/d/npc/obj/goat_blade")->wield("blade");
    carry_object("/d/npc/obj/horn_blade")->wield("secondhand blade");
}
