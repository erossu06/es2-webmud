// /d/blackwind/npc/bandit_thief.c — 黑風山寨 NPC：黑風寨惡賊（老榕道）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>
inherit F_FIGHTER;
inherit "/feature/npc/outlaw.c";   // 土匪檔：殺死的軍人得到戰場功勳

void create()
{
    seteuid(getuid());
    set_name("黑風寨惡賊", ({ "bandit thief", "bandit", "thief" }));
    set_race("human");
    set_class("thief");
    set_level(20);
    set("gender", "male");
    set("age", 25);
    set("long", @LONG
一個賊眉鼠眼的黑風寨惡賊，在老榕樹下晃來晃去，眼珠子骨碌碌地在過路人的腰包上打轉。
LONG
    );
    set_skill("dagger", 40);
    set_skill("dodge", 40);
    set_skill("parry", 30);
    set_power("C");
    setup();
    carry_object("/obj/area/obj/dagger")->wield();
    carry_object("/obj/area/obj/cloth")->wear();
}
