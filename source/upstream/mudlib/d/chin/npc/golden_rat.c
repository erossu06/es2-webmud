// /d/chin/npc/golden_rat.c — 青邪宮 NPC：小金鼠（Golden rat），草原 J40，在草原裡走動。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
// 女兒村匕法解謎（使用者同意，2026-12-17；設計 docs/martial_arts/盜賊_女兒村匕法.md）：
// 聽語小梅說過小雪雪的人，對牠依序說「小雪雪」「女兒村」「語小梅」，身上帶著老牛筋就能把牠綁走。
#include <ansi.h>
#include <npc.h>

#define TENDON      "/d/chin/npc/obj/ox_tendon"
#define Q_ASKED     "daughter_dagger/asked"
#define Q_STEP      "daughter_dagger/rat_step"

private string *words = ({ "小雪雪", "女兒村", "語小梅" });

private object find_tendon(object who)
{
    foreach( object ob in all_inventory(who) )
        if( base_name(ob) == TENDON && !ob->query("bound_rat") ) return ob;
    return 0;
}

void relay_say(object who, string msg)
{
    int step;

    if( !objectp(who) || !userp(who) || !stringp(msg) || !living(this_object()) ) return;
    if( !who->query_temp(Q_ASKED) ) return;
    step = who->query_temp(Q_STEP);
    if( step >= sizeof(words) ) step = 0;
    if( strsrch(msg, words[step]) < 0 ) {
        who->delete_temp(Q_STEP);
        if( strsrch(msg, words[0]) < 0 ) return;
        step = 0;
    }
    step++;
    who->set_temp(Q_STEP, step);
    if( step < sizeof(words) ) {
        message_vision("$N豎起耳朵，鬍鬚抖了抖，怯生生地朝$n望了一眼。\n", this_object(), who, 1);
        return;
    }
    who->delete_temp(Q_STEP);
    call_out("caught", 1, who);
}

void caught(object who)
{
    object tendon;

    if( !objectp(who) || environment(who) != environment() || !living(this_object()) ) return;
    message_vision("$N突然高興地吱吱叫了兩聲，繞著$n的腳邊轉了兩圈。\n", this_object(), who, 1);
    if( !objectp(tendon = find_tendon(who)) ) {
        message_vision("$n彎下腰想抓，手邊卻沒有東西可以綁牠，$N一溜煙又鑽回草叢裡去了。\n",
            this_object(), who, 1);
        return;
    }
    message_vision(CYN "$n趁機彎下腰把$N抓了起來，用身上的老牛筋將牠綁住。\n" NOR, this_object(), who, 1);
    tendon->set("bound_rat", 1);
    tendon->set_name("綁著小金鼠的老牛筋", ({ "tendon" }));
    tendon->set("long", "一條又粗又韌的老牛筋，另一頭綁著一隻毛色金黃的小金鼠，正可憐兮兮地吱吱叫著。\n");
    destruct(this_object());
}

/* 在草原（青邪宮的「動物園」）裡走動，不離開草原。 */
void roam()
{
    object env, room;
    mapping exits;
    string *dirs = ({});

    call_out("roam", 4);
    if( !living(this_object()) || is_fighting() || is_busy() ) return;
    if( !objectp(env = environment()) || random(100) >= 15 ) return;
    if( !mapp(exits = env->query("exits")) ) return;
    foreach( string dir, mixed dest in exits ) {
        if( !stringp(dest) || strsrch(dest, "/d/chin/") != 0 ) continue;
        if( !objectp(room = find_object(dest)) && catch(room = load_object(dest)) ) continue;
        if( objectp(room) && room->query("short") == "草原" )
            dirs += ({ dir });
    }
    if( sizeof(dirs) )
        "/cmds/std/go"->main(this_object(), dirs[random(sizeof(dirs))]);
}

void setup()
{
    ::setup();
    if( clonep() ) call_out("roam", 4);
}

void create()
{
    seteuid(getuid());
    set_name("小金鼠", ({ "golden rat", "rat" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("unit", "隻");
    set("long", "一隻毛色金黃發亮的小老鼠，看起來不像是這片草原上土生土長的，一有風吹草動便緊張得縮成一團，鬍鬚抖個不停。\n");
    set("beast_actions", ({
        ([ "action": "$N撲向$n的$l狠狠咬了一口", "damage_type": "咬傷" ]),
        ([ "action": "$N用爪子往$n的$l抓去", "damage_type": "抓傷" ]),
    }));
    set_beast(1);   // 野獸強度（1～10），數值見 daemon/race/beast.c
    setup();
}
