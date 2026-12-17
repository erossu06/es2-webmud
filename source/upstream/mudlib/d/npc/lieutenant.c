// /d/npc/lieutenant.c — 各區域通用的武官（2026-12-17 由 /d/snow/npc/lieutenant 複製）。
// 雪亭鎮山路、青邪宮上山小路都放這組。

#include <npc.h>

inherit F_SOLDIER;

void create()
{
    set_name("武官", "lieutenant" );
    set_race("human");
    set_class("soldier");
    set_level(30);

    set_skill("twohanded sword", 80);
    set_skill("blade", 60);

    set("age", 36);
    set("long", "這是一名指揮官兵的武官﹐他們通常是軍人中出類拔萃的佼佼者。\n");
    set("vendetta_mark", "authority");
    set("bounty/martial art", 250);
    set("bounty/martial mastery", 150);
    set_power("B");
    setup();
    carry_object( STOCK_ARMOR("cloth") )->wear();
    carry_object("/d/npc/obj/leather_armor")->wear();
    carry_object("/d/npc/obj/helmet")->wear();
    carry_object("/d/npc/obj/clothboot")->wear();
    carry_object( STOCK_WEAPON("broadsword") )->wield();
}

int accept_fight(object ob)
{
    do_chat((: command, "emote 瞪了瞪眼﹐說道﹕滾開滾開﹗少在這裡囉唆﹗":));
    return 0;
}

