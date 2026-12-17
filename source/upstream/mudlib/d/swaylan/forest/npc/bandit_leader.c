// /d/swaylan/forest/npc/bandit_leader.c — 密林 NPC：小頭目（依水嵐縣設計表第五批，docs/AREA_SWAYLAN.md）。

#include <npc.h>
inherit F_FIGHTER;
inherit "/feature/npc/outlaw.c";   // 土匪檔：殺死的軍人得到戰場功勳

void create()
{
    seteuid(getuid());
    set_name("小頭目", ({ "bandit leader", "leader", "bandit" }));
    set_race("human");
    set_class("thief");
    set_level(15);
    set("age", 25);
    set("long", @LONG
盜賊裡管著一小隊人的頭目，身上穿著一副翠玉甲，在一群破衣爛衫的盜賊中顯得格外神氣，說話時總愛揚著下巴。
LONG
    );
    set_skill("sword", 30);
    set_skill("dodge", 30);
    set_skill("parry", 30);
    set_skill("unarmed", 30);
    set_power("B");
    setup();
    carry_object("/obj/area/obj/longsword")->wield();
    carry_object("/d/swaylan/forest/npc/obj/jade_armor")->wear();
    carry_money("silver", 5 + random(26));
}
