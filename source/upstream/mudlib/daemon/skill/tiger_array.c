/*---
description: 虎賁陣訣（NEW 新版武功寫法）。武威軍營的戰術兵法，enable 在「戰術兵法」（strategy）上，
             用 tactic 指令施展三種陣式：鋒矢陣、長蛇陣、方圓陣；手持雙手槍時才能施展，
             同房隊友越多越強；威力看悟性與靈性。設計見 docs/martial_arts/虎賁陣訣.md。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define FACTION "soldier.wuwei"
#define MERIT_NEEDED 30000      // 戰場功勳 3 萬（參將）
#define TICK_SECS 2             // 1 tick = 2 秒
#define PERFORM_MIN 200         // 施展需要的精或氣（目前值）
#define TEAM_MAX 3              // 同房隊友最多算 3 人
#define MOVE(x) "『" x "』"

/* 敘述顏色（使用者指示，2026-12-13）：陣式名稱一律白字（HIW）；人名（$N、$n）可能帶自己的顏色，
 * 名字與陣名之後都要補回整句的顏色，句尾才收 NOR。 */

private void create()
{
    seteuid(getuid());

    art_id    = "tiger_array";
    art_name  = "虎賁陣訣";
    art_usage = "strategy";
    art_desc  = "武威軍營的陣戰兵法。手持長槍布下鋒矢、長蛇、方圓三種陣式，"
                + "一人也能用，同袍在側呼應時威力更大。";
    art_bonus = 0;

    /* 前三招是鋒矢陣連出的槍；第四招是長蛇陣那一槍。陣式用 tactic 指令施展，一般出手不會用到這些招式。 */
    moves = ({
        ([ "name": "鋒矢突刺", "lvl": 0, "attack": 7, "defense": 2, "force": 1, "bonus": 0, "damage_type": "刺傷",
           "action": "$N挺槍直刺﹐槍尖如箭般射向$n的$l" ]),
        ([ "name": "鋒矢突進", "lvl": 0, "attack": 7, "defense": 2, "force": 1, "bonus": 0, "damage_type": "刺傷",
           "action": "$N踏步突進﹐槍鋒帶著風聲扎向$n的$l" ]),
        ([ "name": "鋒矢連環", "lvl": 0, "attack": 8, "defense": 1, "force": 1, "bonus": 0, "damage_type": "刺傷",
           "action": "$N借著陣勢前衝﹐一槍快似一槍地刺向$n的$l" ]),
        ([ "name": "長蛇出洞", "lvl": 0, "attack": 8, "defense": 2, "force": 1, "bonus": 0, "damage_type": "刺傷",
           "action": "$N槍桿一抖如長蛇出洞﹐首尾相應地扎向$n的$l" ]),
    });

    /* 練成 10 級（比照武威槍法、擒拿術）。 */
    art_entry     = 10;
    art_entry_msg = "你終於練成了虎賁陣訣。\n";

    ma_coef  = 10;
    mm_start = 41;
    mm_minus = 40;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("tiger_array");
    setup();
}

/* 戰術兵法：只能 enable 在 strategy 上。 */
int valid_enable(string usage) { return usage == "strategy"; }

/* 學習條件：武威軍營的軍人（平民入伍者），戰場功勳 3 萬以上（參將），而且已經會武威槍法。 */
int valid_learn(object me)
{
    if( !is_faction(me, FACTION) )
        return notify_fail("你不是武威軍營的軍人﹐虎賁陣訣的路數你學不來。\n");
    if( me->query("soldier/from_fighter") )
        return notify_fail("你不是從平民入伍的﹐虎賁陣訣的路數你學不來。\n");
    if( me->query_score("military service") < MERIT_NEEDED )
        return notify_fail("你的戰功還不夠分量﹐虎賁陣訣暫且不能傳給你。\n");
    if( !me->query_learn("wuwei_pike") )
        return notify_fail("你連武威槍法都沒學好﹐談不上布陣。\n");
    return 1;
}

/* 100 級靈性 +1；140 級靈性 +1、悟性 +1；180 級悟性 +1、靈性 +1（各只給一次，使用者定案，2026-11-26）。 */
void skill_advanced(object me, string skill)
{
    int lv;

    ::skill_advanced(me, skill);
    if( !userp(me) ) return;
    lv = me->query_skill("tiger_array", 1);
    foreach(int step in ({ 100, 140, 180 })) {
        if( lv < step || me->query("tiger_array/bonus_" + step) ) continue;
        me->set("tiger_array/bonus_" + step, 1);
        me->set_attr("spi", me->query_attr("spi", 1) + 1);
        if( step > 100 ) {
            me->set_attr("int", me->query_attr("int", 1) + 1);
            tell_object(me, HIY "你對陣勢的領悟更深了一層﹐靈性與悟性都提高了！\n" NOR);
        } else
            tell_object(me, HIY "你對陣勢的領悟更深了一層﹐靈性提高了！\n" NOR);
    }
}

/* ------------------------------------------------------------------
 * tactic（使用者定案，2026-11-26）：tactic <陣式> [on 目標]
 *   arrow  鋒矢陣：連出 1 + 隊友人數 槍（最多 4 槍），每槍都是一般出手；耗目前精的 1/10；冷卻 2 tick。
 *   snake  長蛇陣：一槍刺出，打中後對手停頓（單人 1 tick、有隊友 2 tick），對手悟性靈性高時可能看破；
 *          耗氣上限的 1/20；冷卻 1 tick。
 *   circle 方圓陣：收槍成守勢，短時間內防禦提高（時間到自動取消）；耗氣上限的 1/20；冷卻 2 tick。
 * 隊友 = 同房間、同隊、而且正和同一個對手交手的人，最多算 3 人。
 * 威力 P = 虎賁陣訣等級 + 悟性 + 靈性。
 * 都要手持雙手槍、雙手槍使用武威槍法、正在戰鬥。精（arrow）或氣（snake、circle）目前值要至少 200。
 * ------------------------------------------------------------------ */

private object pick_target(object me, object target)
{
    object ob, *enemies;

    enemies = filter(me->query_enemy(), (: objectp($1) :));
    if( !sizeof(enemies) ) return 0;
    if( !objectp(target) ) return enemies[0];
    foreach(ob in enemies)
        if( ob == target ) return target;
    return 0;
}

private int can_follow(object me, object victim)
{
    return objectp(me) && objectp(victim) && living(me) && living(victim)
        && environment(me) == environment(victim);
}

/* 同房隊友（也正和這個對手交手），最多算 TEAM_MAX 人。 */
private int formation_size(object me, object victim)
{
    object *team, ob;
    int n;

    team = me->query_team();
    if( !pointerp(team) ) return 0;
    foreach(ob in team) {
        if( ob == me || !objectp(ob) || !living(ob) ) continue;
        if( environment(ob) != environment(me) ) continue;
        if( !ob->is_fighting(victim) ) continue;
        n++;
    }
    return n > TEAM_MAX ? TEAM_MAX : n;
}

private int power(object me)
{
    return me->query_skill("tiger_array", 1) + me->query_attr("int") + me->query_attr("spi");
}

/* 鋒矢陣。 */
private int do_arrow(object me, object victim, object weapon, int team)
{
    int i, n, p;
    mapping mv;

    p = power(me);
    message_vision(HIC "$N" HIC "低喝一聲﹐雙手端平長槍﹐槍尖直指$n" HIC "結成" HIW "『鋒矢陣』" NOR "\n", me, victim, 1);
    if( team > 0 )
        message_vision(CYN "同袍的槍尖也隨之並舉﹐陣勢頓時銳不可當。\n" NOR, me, victim, 1);
    n = 1 + team;
    if( n > 4 ) n = 4;
    for( i = 0; i < n; i++ ) {
        if( !can_follow(me, victim) ) break;
        mv = copy(moves[random(3)]);
        mv["attack"] += p / 2;      // 命中隨威力提高
        special_hit(me, victim, weapon, mv, 100, 100, 0);
    }
    return 1;
}

/* 長蛇陣。 */
private int do_snake(object me, object victim, object weapon, int team)
{
    int p, damage, resist;

    p = power(me);
    damage = special_hit(me, victim, weapon, moves[3], 100, 100, 0);
    if( damage <= 0 || !can_follow(me, victim) ) return 1;
    resist = victim->query_attr("int") + victim->query_attr("spi");
    if( random(p + 1) < random(resist + 1) ) {
        message_vision(CYN "$n" CYN "看穿了這一槍的虛實﹐沉住氣穩住了身形。\n" NOR, me, victim, 1);
        return 1;
    }
    message_vision(CYN "$n" CYN "被這一記橫掃的槍桿帶得腳步一亂﹐身形為之一滯。\n" NOR, me, victim, 1);
    victim->start_busy(team > 0 ? 2 : 1);
    return 1;
}

/* 方圓陣：暫時提高防禦，時間到自動取消。 */
void circle_end(object me, int amount)
{
    if( !objectp(me) ) return;
    me->add_temp("apply/defense", -amount);
    me->delete_temp("tiger_array/circle");
    if( objectp(environment(me)) && living(me) )
        message_vision(CYN "$N" CYN "收槍而立﹐陣勢漸漸散去。\n" NOR, me, 0, 1);
}

private int do_circle(object me, object victim, object weapon, int team)
{
    int amount, ticks;

    if( me->query_temp("tiger_array/circle") )
        return notify_fail("方圓陣的陣勢還沒散﹐不必再布。\n");
    amount = 10 + power(me) / 5;
    if( amount > 60 ) amount = 60;
    ticks = 5 + 3 * team;
    message_vision(HIC "$N" HIC "雙手握槍橫在身前﹐槍桿緩緩一轉結成" HIW "『方圓陣』" HIC "﹐槍影護住周身。\n" NOR, me, 0, 1);
    if( team > 0 )
        message_vision(CYN "有同袍在側呼應﹐陣勢更顯穩固。\n" NOR, me, 0, 1);
    me->add_temp("apply/defense", amount);
    me->set_temp("tiger_array/circle", amount);
    call_out("circle_end", ticks * TICK_SECS, me, amount);
    return 1;
}

/* 經驗（使用者定案，2026-12-01）：每次成功布陣，虎賁陣訣與戰術兵法各加一次智力公式的點數
 * （同戰鬥中武功的算法）；同房隊友越多加得越多（每位隊友多加一半）。 */
private void gain_exp(object me, int team)
{
    int exp;

    exp = COMBAT_D->int_formula_exp(me);
    exp += exp * team / 2;
    me->improve_skill_exact("tiger_array", exp);
    me->improve_skill_exact("strategy", exp);
}

/* tactic 指令（cmds/std/tactic.c）呼叫：act 是陣式名稱（arrow、snake、circle），target 可以是 0。 */
int tactic_action(object me, string act, object target)
{
    object victim, weapon;
    int cost, cd, team;
    string name, res, label;

    switch( act ) {
    case "arrow":  name = "鋒矢陣"; break;
    case "snake":  name = "長蛇陣"; break;
    case "circle": name = "方圓陣"; break;
    default:
        return notify_fail("虎賁陣訣沒有這種陣式。\n");
    }

    if( !me->is_fighting() )
        return notify_fail("你必須在戰鬥中才能布下" + name + "。\n");
    if( !objectp(weapon = me->query_temp("weapon/twohanded pike")) )
        return notify_fail("你必須手持雙手槍才能布下" + name + "。\n");
    /* 雙手槍要使用武威槍法才能布陣（使用者指示，2026-12-14）。 */
    if( me->skill_mapped("twohanded pike") != "wuwei_pike" )
        return notify_fail("需搭配武威槍法才可布" + name + "。\n");
    victim = pick_target(me, target);
    if( !objectp(victim) )
        return notify_fail("你並未與這個人交手。\n");

    if( me->query_temp("tiger_array/cd/" + act) > time() )
        return notify_fail("你的氣息尚未平復﹐還布不出" + name + "。\n");
    if( act == "arrow" ) {
        res = "gin"; label = "精";
        cost = me->query_stat("gin") / 10; cd = 2;
    } else {
        res = "kee"; label = "氣";
        cost = me->query_stat_maximum("kee") / 20; cd = act == "circle" ? 2 : 1;
    }
    if( me->query_stat(res) < PERFORM_MIN || me->query_stat(res) <= cost )
        return notify_fail("你的" + label + "不足﹐布不出" + name + "。\n");

    team = formation_size(me, victim);
    if( act == "circle" && me->query_temp("tiger_array/circle") )
        return notify_fail("方圓陣的陣勢還沒散﹐不必再布。\n");

    me->consume_stat(res, cost);
    me->set_temp("tiger_array/cd/" + act, time() + cd * TICK_SECS);
    gain_exp(me, team);

    switch( act ) {
    case "arrow":  return do_arrow(me, victim, weapon, team);
    case "snake":  return do_snake(me, victim, weapon, team);
    default:       return do_circle(me, victim, weapon, team);
    }
}
