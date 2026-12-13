// /d/blackwind/npc/hill_bandit.c — 黑風山寨 NPC：黑風山土匪（山谷中）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>
inherit F_FIGHTER;

// 張霸動手時一起上。
static void heart_beat()
{
    object boss, *enemy;

    ::heart_beat();
    if( !this_object() || !living(this_object()) || is_fighting() || !environment() ) return;
    if( !objectp(boss = present("chang ba", environment())) || !boss->is_fighting() ) return;
    enemy = boss->query_enemy();
    foreach( object ob in enemy )
        if( objectp(ob) && environment(ob) == environment() ) {
            message_vision("$N大喝一聲﹐提刀衝上來助陣﹗\n", this_object());
            kill_ob(ob);
            break;
        }
}

void create()
{
    seteuid(getuid());
    set_name("黑風山土匪", ({ "hill bandit", "bandit" }));
    set_race("human");
    set_class("fighter");
    set_level(30);
    set("gender", "male");
    set("age", 30);
    set("long", @LONG
一個跟在張霸身邊的黑風山土匪，滿臉橫肉，腰間插著一把鋼刀，在廢墟裏東翻西找，像是在搜刮還能用的東西。
LONG
    );
    set_skill("blade", 60);
    set_skill("dodge", 50);
    set_skill("parry", 50);
    set_power("B");
    setup();
    carry_object("/d/npc/obj/steelblade")->wield();
    carry_object("/d/npc/obj/hemp_cloth")->wear();
}
