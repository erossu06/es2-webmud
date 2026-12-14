// /d/blackwind/npc/wife_hsiao.c — 黑風山寨 NPC：蕭夫人，武術教頭蕭秋山的妻子。
// 2026-12-14 使用者指示放在教頭居所（d/blackwind/instructor_home.c），不主動攻擊，戰場功勳 50。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("蕭夫人", ({ "wife hsiao", "wife", "hsiao" }));
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "female");
    set("age", 32);
    set("long", @LONG
一個眉目溫婉的婦人，鬢邊簪著一朵素淨的絹花，手裡總拈著針線。她說話輕聲細語，與這座殺氣騰騰的山寨格格不入，寨裡的漢子見了她，也都收斂幾分。
LONG
    );
    // 擊殺者獲得戰場功勳。
    set("bounty", ([ "military service": 50 ]));
    set_power("C");
    setup();
    carry_object("/d/npc/obj/coarse_cloth")->wear();   // 粗布衣
}
