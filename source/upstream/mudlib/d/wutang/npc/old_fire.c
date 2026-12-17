// /d/wutang/npc/old_fire.c — 五堂鎮 NPC：老火（依五堂鎮設計表）。
// 拉人力車往返青邪廣場與五堂鎮口（使用者指示，2026-12-12），共用檔見 npc/rickshaw.c。

#include <npc.h>
inherit F_VILLAGER;
inherit "/d/wutang/npc/rickshaw";

void create()
{
    seteuid(getuid());
    set_name("老火", ({ "old fire", "fire" }));
    set_race("human");
    set_class("commoner");
    set_level(1);
    set("age", 55);
    set("long", @LONG
拉車多年的壯漢，雖然頗有年紀但依然勝任愉快。
LONG
    );
    set_skill("unarmed", 2);
    set_skill("dodge", 2);
    set_skill("parry", 2);
    set("cart_room", "/d/wutang/rickshaw_fire");
    set("rickshaw_partner", "/d/chin/npc/young_man");
    set("rickshaw", ([
        "pitch"        : "往$DEST去嘍！$PRICE一趟，老漢的車穩當，包您坐得舒舒服服！",
        "short"        : "客倌，這可不夠囉。打這兒到$DEST，車錢是$PRICE，老漢做的是老實生意。",
        "over"         : "使不得、使不得！打這兒到$DEST就$PRICE，多的老漢不收，客倌收回去吧。",
        "accept"       : "成！客倌坐穩了，老漢這就拉您往$DEST去。",
        "depart"       : "$N等$n坐穩了，雙手一抬車把，邁開大步往大路上走去。",
        "stop"         : "$N放下車把，把車停得四平八穩，回頭說道：「客倌，到了。」",
        "arrive"       : "$N把車在路邊停得穩穩當當，伸手扶$n下了車。",
        "farewell"     : "客倌慢走，路上當心哪！",
        "ready"        : "瞧見小鼠兒來了，把煙桿往腰上一插，彎腰拍掉車輪上的泥巴。",
        "handover"     : "小鼠兒，你來得正好，這兒交給你，老漢到$DEST那頭攬客去。",
        "leave_alone"  : "$N朝小鼠兒點點頭，拉起空車，邁開大步往大路上去了。",
        "arrive_alone" : "$N拉著空車大步走來，把車停在路邊，捶了捶腰。",
    ]));
    // 約 5～7 tick 說一句（每 tick 16% 機率）。
    set("chat_chance", 15);
    set("chat_msg", ({
        "老火捶了捶腰，哈哈笑道：「拉了大半輩子的車，這兩條腿可還硬朗得很！」\n",
        "老火叼著煙桿，瞇眼望著遠處的大路：「這陣子出門的人可真多啊。」\n",
        (: pitch :),
    }));
    set_power("C");
    setup();
    start_rickshaw();
}
