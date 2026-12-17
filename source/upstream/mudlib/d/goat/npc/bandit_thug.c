// /d/goat/npc/bandit_thug.c — 野羊山寨裡的山賊（數值沿用李家村事件的同名山賊 /d/lee/npc/bandit_thug.c）。
// 待在原地不走動，看到玩家就主動出手（使用者定案，2026-12-16，docs/AREA_GOAT.md）。

inherit "/custom/legacy_npc/legacy_npc";
inherit "/feature/npc/outlaw.c";   // 土匪檔：殺死的軍人得到戰場功勳

void create()
{
    seteuid(getuid());
    set_name("野羊山毛賊", ({ "bandit thug", "bandit" }));
    set_race("human");
    set_class("fighter");
    set_level(40);
    set("gender", "male");
    set("age", 18);
    set("long",
        "一個年紀輕輕的毛賊，手裡的羊頭刀握得比誰都緊，一副生怕被人看輕的模樣。\n");
    set_skill("rough-blade", 50);
    map_skill("blade", "rough-blade");
    map_skill("parry", "rough-blade");
    set("attitude", "aggressive");   // 看到玩家就下殺手（不設 legacy_patrol，所以不走動）
    set_power("B");
    setup();
    carry_object("/d/npc/obj/goat_blade")->wield("blade");
}
