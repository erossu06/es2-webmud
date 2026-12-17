// /d/goat/npc/scout.c — 野羊山探子（小屋）。身上帶著野羊山腰牌，殺了他就拿得到
// （使用者定案，2026-12-16：B 級、20 歲、盜賊、單刀、布衣，docs/AREA_GOAT.md）。
// 李家村事件另有一名同名探子（d/lee/npc/bandit_scout.c），程式各自獨立。
#include <npc.h>

inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳

void create()
{
    seteuid(getuid());
    set_name("野羊山探子", ({ "bandit scout", "scout", "bandit" }));
    set_race("human");
    set_class("thief");
    set_level(30);
    set("gender", "male");
    set("age", 20);
    set("long", "一個精瘦的年輕漢子﹐一雙眼珠子骨碌碌地轉個不停﹐粗布衣裳上沾滿了泥土。\n");
    set_power("B");
    set("attitude", "peaceful");   // 不主動攻擊（土匪檔預設主動攻擊，使用者指示 2026-12-17）
    setup();
    carry_object("/obj/area/obj/blade")->wield();
    carry_object("/obj/area/obj/cloth")->wear();
    carry_object("/d/goat/npc/obj/goat_tally");
}
