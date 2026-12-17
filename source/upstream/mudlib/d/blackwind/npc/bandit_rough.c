// /d/blackwind/npc/bandit_rough.c — 黑風山寨 NPC：黑風寨悍匪（山頂、老榕道、湖邊森林）。
// 區域文件見 docs/AREA_BLACKWIND.md。

inherit "/custom/legacy_npc/legacy_npc";
inherit "/feature/npc/outlaw.c";   // 土匪檔：殺死的軍人得到戰場功勳

void create()
{
    seteuid(getuid());
    set_name("黑風寨悍匪", ({ "fierce bandit", "bandit" }));
    set_race("human");
    set_class("fighter");
    set_level(25);
    set("gender", "male");
    set("age", 35);
    set("long", @LONG
一個身材魁梧的悍匪，敞著胸膛露出一身刀疤，手裏的大刀磨得雪亮，見了生人便兩眼冒火。
LONG
    );
    set("attitude", "aggressive");   // 看到玩家就下殺手
    set("legacy_patrol", 1);   // 在同一區域內巡邏
    set_skill("blade", 50);
    set_skill("dodge", 40);
    set_skill("parry", 40);
    set_power("B");
    setup();
    carry_object("/obj/area/obj/glaive")->wield();
    carry_object("/d/npc/obj/cowhide_vest")->wear();
}
