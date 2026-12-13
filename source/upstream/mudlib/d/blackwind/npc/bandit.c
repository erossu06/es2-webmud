// /d/blackwind/npc/bandit.c — 黑風山寨 NPC：黑風寨土匪（黑風道）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("黑風寨土匪", ({ "bandit" }));
    set_race("human");
    set_class("fighter");
    set_level(15);
    set("gender", "male");
    set("age", 28);
    set("long", @LONG
一個黑風寨的小嘍囉，腰間纏著黑布帶，手裏提著一把單刀，守在寨門口吆五喝六，倒也有幾分架勢。
LONG
    );
    set_skill("blade", 30);
    set_skill("dodge", 30);
    set_skill("parry", 30);
    set_power("C");
    setup();
    carry_object("/obj/area/obj/blade")->wield();
    carry_object("/obj/area/obj/cloth")->wear();
}
