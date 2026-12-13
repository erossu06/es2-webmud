// /d/qiaoyin_east/npc/traveler.c — 喬陰東郊 NPC：過路旅人（林間道，舊站紀錄）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("過路旅人", ({ "traveler" }));
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "male");
    set("age", 30);
    set("long", @LONG
一個風塵僕僕的旅人，背著包袱，草鞋上沾滿了泥，正急著趕路翻過山丘往喬陰縣去。
LONG
    );
    set_power("C");
    setup();
    carry_object("/obj/area/obj/shortsword")->wield();
    carry_object("/obj/area/obj/cloth")->wear();
}
