// /d/blackwind/npc/guan_pai.c — 黑風山寨 NPC：黑風惡煞 關裴（地下通道）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("關裴", ({ "guan pai", "guan", "pai" }));
    set("title", "黑風惡煞");
    set_race("human");
    set_class("fighter");
    set_level(35);
    set("gender", "male");
    set("age", 42);
    set("long", @LONG
關裴是黑風寨看守地牢的頭領，與把守寨門的季佩並稱黑風惡煞，一雙三角眼陰鷙狠毒，牢裏的俘虜沒有一個不怕他。
LONG
    );
    set_skill("blade", 70);
    set_skill("dodge", 60);
    set_skill("parry", 60);
    // 擊殺者獲得戰場功勳。
    set("bounty", ([ "military service": 400 ]));
    set_power("B");
    setup();
    carry_object("/d/npc/obj/steelblade")->wield();
    carry_object("/d/npc/obj/leather_armor")->wear();
}
