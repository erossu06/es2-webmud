// /d/blackwind/npc/chi_pai.c — 黑風山寨 NPC：黑風惡煞 季佩（黑風道）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>
#include <npc.h>
inherit F_FIGHTER;

// 有人從寨門進來，季佩就叫人把寨門關上（舊站紀錄：關著的時候出口只剩 north）。
void init()
{
    object ob = this_player();

    ::init();
    if( objectp(ob) && userp(ob) && living(this_object()) )
        call_out("close_gate", 1);
}

void close_gate()
{
    object env = environment();

    if( !objectp(env) || !living(this_object()) ) return;
    if( env->query_door("out", "status") & DOOR_CLOSED ) return;
    message_vision("$N一揮手﹐喝令手下把寨門重重地關上了。\n", this_object());
    env->close_door("out");
}

void create()
{
    seteuid(getuid());
    set_name("季佩", ({ "chi pai", "chi", "pai" }));
    set("title", "黑風惡煞");
    set_race("human");
    set_class("fighter");
    set_level(35);
    set("gender", "male");
    set("age", 40);
    set("long", @LONG
季佩是把守黑風寨寨門的頭領，一張臉黑裏透青，左頰一道刀疤從眼角斜斜劃到嘴邊，嘍囉們見了他都不敢大聲說話。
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
    carry_object("/custom/armor/finger/finger_ring")->wear();   // 手指虎（使用者指示，2026-12-14）
}
