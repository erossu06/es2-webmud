// /d/goat/npc/fierce_bandit.c — 野羊山寨裡的山賊（數值沿用李家村事件的同名山賊 /d/lee/npc/fierce_bandit.c）。
// 待在原地不走動，看到玩家就主動出手（使用者定案，2026-12-16，docs/AREA_GOAT.md）。

inherit "/custom/legacy_npc/legacy_npc";
inherit "/feature/npc/outlaw.c";   // 土匪檔：殺死的軍人得到戰場功勳

void create()
{
    seteuid(getuid());
    set_name("野羊山山賊", ({ "fierce bandit", "bandit" }));
    set_race("human");
    set_class("fighter");
    set_level(40);
    set("gender", "male");
    set("age", 22);
    set("long",
        "一個滿臉橫肉的山賊，手裡提著一把羊頭刀，走起路來東張西望，一看見有人就兩眼放光。\n");
    set_skill("rough-blade", 70);
    map_skill("blade", "rough-blade");
    map_skill("parry", "rough-blade");
    set("attitude", "aggressive");   // 看到玩家就下殺手（不設 legacy_patrol，所以不走動）
    set_power("B");
    setup();
    carry_object("/d/npc/obj/goat_blade")->wield("blade");
}
