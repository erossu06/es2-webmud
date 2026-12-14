// /d/blackwind/npc/bandit.c — 黑風山寨 NPC：黑風寨土匪（黑風道、山谷中）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>
inherit F_FIGHTER;

// 張霸動手時一起上（山谷中的兩個土匪；寨門口的沒有張霸，不受影響）。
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
    set_name("黑風寨土匪", ({ "bandit" }));
    set_race("human");
    set_class("fighter");
    set_level(15);
    set("gender", "male");
    set("age", 28);
    set("long", @LONG
一個黑風寨的小嘍囉，腰間纏著黑布帶，手裏提著一把單刀，守在寨門口吆五喝六，倒也有幾分架勢。
LONG
    );
    set_skill("blade", 30);
    set_skill("dodge", 30);
    set_skill("parry", 30);
    // 擊殺者獲得戰場功勳。
    set("bounty", ([ "military service": 250 ]));
    set_power("C");
    setup();
    carry_object("/obj/area/obj/blade")->wield();
    carry_object("/obj/area/obj/cloth")->wear();
}
