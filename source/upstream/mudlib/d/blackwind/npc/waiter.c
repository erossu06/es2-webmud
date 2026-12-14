// /d/blackwind/npc/waiter.c — 黑風山寨 NPC：小夥計（山腳下）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("小夥計", ({ "waiter" }));
    set_race("human");
    set_class("commoner");
    set_level(1);
    set("gender", "male");
    set("age", 16);
    set("long", @LONG
茶棚裏跑腿的小夥計，肩上搭著一條汗巾，手腳俐落，見了路過的客人就招呼著進棚歇腳。
LONG
    );
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 客倌﹐上山的路不好走﹐先進棚子喝碗涼茶歇歇腳吧。" :),
    }));
    set_power("C");
    setup();
    carry_object("/obj/area/obj/cloth")->wear();
}
