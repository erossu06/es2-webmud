// /d/chin/npc/young_man.c — 青邪廣場 NPC：小鼠兒（依五堂鎮設計表）。
// 拉人力車往返青邪廣場與五堂鎮口（使用者指示，2026-12-12），共用檔見 /d/wutang/npc/rickshaw.c。
// 與老火一邊一隻：小鼠兒由青邪廣場 T44 產生、老火由五堂鎮口產生，比照老駱與小黃（使用者指示，2026-12-18）。

#include <npc.h>
inherit F_VILLAGER;
inherit "/d/wutang/npc/rickshaw";

void create()
{
    seteuid(getuid());
    set_name("小鼠兒", ({ "young man", "man" }));
    set_race("human");
    set_class("commoner");
    set_level(1);
    set("age", 15);
    set("long", @LONG
努力拉車的小伙子，經常往返兩地、服務鄉親。
LONG
    );
    set_skill("unarmed", 2);
    set_skill("dodge", 2);
    set_skill("parry", 2);
    set("cart_room", "/d/wutang/rickshaw_mouse");
    set("rickshaw_partner", "/d/wutang/npc/old_fire");
    set("rickshaw_yields", 1);      // 與老火同時到時，由小鼠兒讓位
    set("rickshaw", ([
        "pitch"        : "客倌要往$DEST去嗎？只要$PRICE，小的拉得又快又穩！",
        "short"        : "客倌，這點錢不夠哪。從這兒往$DEST，車錢是$PRICE，小的不敢多收也不敢少收。",
        "over"         : "哎呀，客倌給多了，小的不能收！從這兒往$DEST就是$PRICE，一文也不多拿。",
        "accept"       : "好咧！客倌請上車，小的這就送您往$DEST去！",
        "depart"       : "$N扶著$n在車座上坐穩，抓起車把，一溜小跑上了大路。",
        "stop"         : "$N慢下腳步，把車穩穩停在路邊，回頭笑道：「到嘍！」",
        "arrive"       : "$N把車在路邊停穩，扶著$n下了車。",
        "farewell"     : "客倌慢走，下回還坐小的的車啊！",
        "ready"        : "瞧見老火來了，連忙把車座拍乾淨，又把車把上的布條重新纏緊。",
        "handover"     : "火叔，這兒交給您啦，小的到$DEST那頭候著！",
        "leave_alone"  : "$N朝老火揮揮手，拉起空車，一溜小跑往大路上去了。",
        "arrive_alone" : "$N拉著空車一路小跑而來，把車停在路邊，抹了把額頭上的汗。",
    ]));
    // 約 5～7 tick 說一句（每 tick 16% 機率）。
    set("chat_chance", 15);
    set("chat_msg", ({
        "小鼠兒擦了擦額頭上的汗，拍拍車座：「客倌要上哪兒去？小的拉得又快又穩！」\n",
        "小鼠兒蹲在車旁啃著乾糧，眼睛還不時瞄向路口，深怕錯過了客人。\n",
        (: pitch :),
    }));
    set_power("C");
    setup();
    start_rickshaw();
}
