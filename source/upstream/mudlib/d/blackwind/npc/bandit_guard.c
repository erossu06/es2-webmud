// /d/blackwind/npc/bandit_guard.c — 黑風山寨 NPC：黑風寨守衛（老榕道）。
// 區域文件見 docs/AREA_BLACKWIND.md。

inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("黑風寨守衛", ({ "bandit guard", "guard" }));
    set_race("human");
    set_class("fighter");
    set_level(30);
    set("gender", "male");
    set("age", 32);
    set("long", @LONG
一個守在寨中要道的黑風寨守衛，身穿皮甲，手按刀柄，目光在來人身上掃來掃去，神情十分警覺。
LONG
    );
    set("legacy_aggressive", 1);   // 看到玩家就下殺手
    set_skill("blade", 60);
    set_skill("dodge", 50);
    set_skill("parry", 50);
    // 擊殺者獲得戰場功勳。
    set("bounty", ([ "military service": 250 ]));
    set_power("B");
    setup();
    carry_object("/d/npc/obj/steelblade")->wield();
    carry_object("/d/npc/obj/cowhide_vest")->wear();
}
