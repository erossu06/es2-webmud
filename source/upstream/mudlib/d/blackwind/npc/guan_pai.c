// /d/blackwind/npc/guan_pai.c — 黑風山寨 NPC：黑風惡煞 關裴（地下通道）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳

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
    set_power("B");
    set("attitude", "peaceful");   // 不主動攻擊（土匪檔預設主動攻擊，使用者指示 2026-12-17）
    setup();
    carry_object("/d/npc/obj/steelblade")->wield();
    carry_object("/d/npc/obj/leather_armor")->wear();
}
