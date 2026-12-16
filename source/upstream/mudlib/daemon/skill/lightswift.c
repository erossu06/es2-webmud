/*---
description: 小孚遊功（NEW 新版武功寫法）。隱教四大護教神功之一，既是內功心法，也是輕功步法，
             可 enable 在 force 與 dodge。沒有特殊能力，練成後每升一級精 +2、神 +1。
             exert lightswift 打坐修練。設計見 docs/martial_arts/隱教_門派設計.md。
---*/
#include <ansi.h>

inherit "/std/martial_art";

#define FACTION "thief.yin"
#define ENTRY   15          // 練成等級（舊站紀錄）

/* 閃躲敘述：接在對方出招敘述後面，只有閃過時才出現。$N 出招的人，$n 閃避的人。 */
string *dodge_actions = ({
    "$n足尖輕輕一點﹐整個人像被風托起似的飄開數尺﹐$N這一招只撈到一陣清風",
    "$n身子一斜貼著$N的招式滑了過去﹐衣袂翻飛間已在三步之外",
    "$n腰肢一擰倒縱而起﹐落地時悄無聲息﹐$N的攻勢全數落在空處",
    "$n腳下似動未動﹐身影卻已飄到$N身側﹐教人看不清是如何走過去的",
});

private void create()
{
    seteuid(getuid());

    art_id    = "lightswift";
    art_name  = "小孚遊功";
    art_usage = "force";
    art_desc  = "隱教四大護教神功之一，既是內功心法，也是輕功步法；"
                + "一百多年前「無影神劍」左翩所創。";

    art_entry = ENTRY;

    /* 每級武術造詣 等級 × 10；30 級起武學之道 (等級 - 29) × 10。 */
    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("lightswift");
    setup();
}

/* 內功兼輕功：可以 enable 在內功或閃躲。 */
int valid_enable(string usage)
{
    return usage == "force" || usage == "dodge";
}

/* 學習條件：隱教弟子（向利丰華 acquire lightswift）。 */
int valid_learn(object me)
{
    if( !is_faction(me, FACTION) )
        return notify_fail("你不是隱教弟子﹐無從修練小孚遊功。\n");
    return 1;
}

/* 內功不會拿來出招。 */
void attack_using(object me, object opponent, object weapon) { }

void skill_completed(object me, string skill)
{
    tell_object(me, HIW "你終於練成了小孚遊功﹐吐納之間身子輕得像要隨風而起。\n" NOR);
}

/* 每級獎勵（引擎）；練成之後每升一級精上限 +2、神上限 +1（舊站數值）。 */
void skill_advanced(object me, string skill)
{
    ::skill_advanced(me, skill);

    if( !userp(me) ) return;
    if( me->query_skill("lightswift", 1) > ENTRY ) {
        me->advance_stat("gin", 2);
        me->advance_stat("sen", 1);
    }
}

/* 修習：每回合消耗 精 3、氣 2、神 2（受傷減少上限 精 1、神 1），
 * 得到 基本公式 + random(身法) 的小孚遊功點數，同時累積基本內功。 */
int do_exercise(object me)
{
    if( me->query_stat("gin") < 4 || me->query_stat("kee") < 3 || me->query_stat("sen") < 3 ) {
        tell_object(me, "你只覺氣息越來越浮﹐再也守不住小孚遊功的那一縷真氣。\n");
        return 0;
    }

    me->consume_stat("gin", 3);
    me->damage_stat("gin", 1);
    me->consume_stat("kee", 2);
    me->consume_stat("sen", 2);
    me->damage_stat("sen", 1);

    me->improve_restored_force_tick();
    me->improve_skill_exact("lightswift",
        COMBAT_D->int_formula_exp(me)
        + random(me->query_attr("dex")));
    return 1;
}

int halt_exercise(object me, object owner, object from, string how)
{
    return 1;
}

varargs int exert_function(object me, string func, object target)
{
    switch(func) {
    case "lightswift":
        message_vision(HIC "$N盤膝坐下﹐呼吸漸漸細長﹐整個人靜得像一片將落未落的葉子。\n" NOR, me, 0, 1);
        me->start_busy((: do_exercise, me :), (: halt_exercise, me :));
        return 1;
    default:
        return notify_fail("小孚遊功沒有這種功能。\n");
    }
}

/* 閃避機率照 ES2 原本的公式，身法只提供有效閃躲值；這裡先選好一句閃避敘述。 */
int dodge_using(object me, int ability, int strength, object from)
{
    object attacker;

    if( objectp(me) && objectp(from) ) {
        attacker = from;
        if( !from->is_character()
        &&  objectp(environment(from)) && environment(from)->is_character() )
            attacker = environment(from);

        if( attacker->is_character() && attacker != me )
            attacker->set_temp("defend_message",
                dodge_actions[random(sizeof(dodge_actions))]);
    }

    return me->query_skill("dodge");
}
