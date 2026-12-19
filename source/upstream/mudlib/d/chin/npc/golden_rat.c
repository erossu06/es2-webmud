// /d/chin/npc/golden_rat.c — 青邪宮 NPC：小金鼠（Golden rat），草原 J40，在草原裡走動。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
// 女兒村匕法解謎（使用者同意，2026-12-17；2026-12-20 使用者調整；設計 docs/martial_arts/盜賊_女兒村匕法.md）：
// - 身上帶著尋找標記（聽語小梅說完小雪雪的事）又帶著老牛筋的人碰到牠，牠被香味吸引、停下不走；
//   那人離開這格就恢復走動；5 tick 內沒說出「小雪雪」，牠也會走開。
// - 對牠依序說「小雪雪」「女兒村」「語小梅」，身上帶著老牛筋就能把牠綁走；前兩句各有一行只給說話的人看的提示。
#include <ansi.h>
#include <npc.h>

#define TENDON      "/d/chin/npc/obj/ox_tendon"
#define Q_ASKED     "daughter_dagger/asked"
#define Q_STEP      "daughter_dagger/rat_step"
#define WAIT        10      // 5 tick

private string *words = ({ "小雪雪", "女兒村", "語小梅" });
private object charmed;     // 被這位玩家的香味吸引，停著不走

void move_away();

private object find_tendon(object who)
{
    foreach( object ob in all_inventory(who) )
        if( base_name(ob) == TENDON && !ob->query("bound_rat") ) return ob;
    return 0;
}

private int is_charmed()
{
    if( objectp(charmed) && environment(charmed) == environment() ) return 1;
    charmed = 0;
    return 0;
}

void init()
{
    object who = this_player();

    ::init();
    if( !userp(who) || !living(this_object()) ) return;
    if( charmed != who && is_charmed() ) return;     // 正被別人的香味吸引著
    if( !who->query_temp(Q_ASKED) || !objectp(find_tendon(who)) ) return;
    charmed = who;
    who->delete_temp(Q_STEP);
    message_vision("$N被$n身上的香味吸引，怔怔地不動望著$n。\n", this_object(), who, 1);
    remove_call_out("lose_interest");
    call_out("lose_interest", WAIT, who);
}

/* 5 tick 內沒說出「小雪雪」：不再理會，走到相鄰的草原。 */
void lose_interest(object who)
{
    if( charmed != who ) return;
    charmed = 0;
    if( objectp(who) && environment(who) == environment() ) move_away();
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
    if( step == 1 ) {
        if( charmed == who ) remove_call_out("lose_interest");
        message_vision("$N豎起耳朵，鬍鬚抖了抖，怯生生地朝$n望了一眼。\n", this_object(), who, 1);
        tell_object(who, "（你或許該提提語小梅來的地方）\n");
        return;
    }
    if( step == 2 ) {
        message_vision("$N慢慢地靠近$n，似乎不再那麼害怕。\n", this_object(), who, 1);
        tell_object(who, "（你或許可以說出牠主人的名字來吸引牠）\n");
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

/* 走到相鄰的草原（青邪宮的「動物園」），不離開草原。 */
void move_away()
{
    object env, room;
    mapping exits;
    string *dirs = ({});

    if( !objectp(env = environment()) || !mapp(exits = env->query("exits")) ) return;
    foreach( string dir, mixed dest in exits ) {
        if( !stringp(dest) || strsrch(dest, "/d/chin/") != 0 ) continue;
        if( !objectp(room = find_object(dest)) && catch(room = load_object(dest)) ) continue;
        if( objectp(room) && room->query("short") == "草原" )
            dirs += ({ dir });
    }
    if( sizeof(dirs) )
        "/cmds/std/go"->main(this_object(), dirs[random(sizeof(dirs))]);
}

/* 每 2 tick 擲一次，15% 機率走動；被香味吸引時停著不走。 */
void roam()
{
    call_out("roam", 4);
    if( !living(this_object()) || is_fighting() || is_busy() || is_charmed() ) return;
    if( random(100) >= 15 ) return;
    move_away();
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
