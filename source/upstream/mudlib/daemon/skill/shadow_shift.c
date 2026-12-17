/*---
description: 移形換影（NEW 新版武功寫法）。隱教第二套內功，可 enable 在 force 與 dodge。
             只能靠閃躲修練（exert shadow shift 不給經驗）。
             exert refresh／balance／fade shadow（無影千重）。
             與鷹爪功同時運起時可在戰鬥中快速背刺（見 eagle_claw.c 的 combat_backstab()）。
             設計見 docs/martial_arts/隱教_門派設計.md。
---*/
#include <ansi.h>

inherit "/std/martial_art";

#define FACTION   "thief.yin"
#define ENTRY     10        // 練成等級
#define BONUS_LV  100       // 機敏 +1、根骨 +1、神上限 +30（只給一次）
#define FADE_LV   120       // 無影千重
#define FADE_COST 100       // 精、神各 100（使用者定案，2026-12-16）
#define FADE_TICK 60        // 持續 60 tick（一 tick 兩秒）

/* 閃躲敘述：$N 出招的人，$n 閃避的人。 */
string *dodge_actions = ({
    "$n身形一晃留下一道殘影﹐$N這一招穿影而過﹐真身早已不在原處",
    "$n的身影忽左忽右﹐$N一時看不清虛實﹐這一招打了個空",
    "$N明明打中了$n﹐手下卻空空蕩蕩﹐原來只是一道淡去的虛影",
    "$n身子微微一側﹐原地竟還留著一個模糊的身影﹐$N這一招結結實實落在了影子上",
});

private void create()
{
    seteuid(getuid());

    art_id    = "shadow shift";
    art_name  = "移形換影";
    art_usage = "force";
    art_desc  = "隱教的第二套內功，真氣流轉之際身影虛實相生；"
                + "只能在身法騰挪之間練成，大成之後能化出重重虛影。";

    art_entry = ENTRY;

    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("shadow shift");
    setup();
}

int valid_enable(string usage)
{
    return usage == "force" || usage == "dodge";
}

/* 學習條件：隱教弟子、人物等級 10、小孚遊功練到個人上限（天賦值）（使用者定案，2026-12-16）。 */
int valid_learn(object me)
{
    int lv;

    if( !is_faction(me, FACTION) )
        return notify_fail("你不是隱教弟子﹐無從修練移形換影。\n");
    if( me->query_level() < 10 )
        return notify_fail("你的根基尚淺﹐還領會不了移形換影的心法。\n");
    lv = me->query_skill("lightswift", 1);
    if( lv < 1 || lv < me->query_personal_skill_cap("lightswift") )
        return notify_fail("你的小孚遊功尚未練到極處﹐還無法轉修移形換影。\n");
    return 1;
}

void attack_using(object me, object opponent, object weapon) { }

void skill_completed(object me, string skill)
{
    tell_object(me, HIW "你終於練成了移形換影﹐真氣流轉之際身影已能虛實相生。\n" NOR);
}

/* 練成之後每升一級精、氣、神上限 +2／+2／+1；
 * 100 級：機敏 +1、根骨 +1、神上限 +30（只給一次）。 */
void skill_advanced(object me, string skill)
{
    int lv;

    ::skill_advanced(me, skill);

    if( !userp(me) ) return;
    lv = me->query_skill("shadow shift", 1);
    if( lv > ENTRY ) {
        me->advance_stat("gin", 2);
        me->advance_stat("kee", 2);
        me->advance_stat("sen", 1);
    }
    if( lv >= BONUS_LV && !me->query("shadow_shift/bonus_100") ) {
        me->set("shadow_shift/bonus_100", 1);
        me->set_attr("dex", me->query_attr("dex", 1) + 1);
        me->set_attr("con", me->query_attr("con", 1) + 1);
        me->advance_stat("sen", 30);
        tell_object(me, HIW "你的移形換影更上一層﹐身手比從前更加靈便﹐筋骨也結實了幾分。\n" NOR);
    }
}

/* refresh：消耗氣 等級/6，回復精 等級 × 1.5；自身停頓 1 回合。 */
int do_refresh(object me)
{
    int sk, cost;

    sk = me->query_skill("shadow shift", 1);
    cost = sk / 6;
    if( me->query_stat("kee") <= cost )
        return notify_fail("你氣血虛浮﹐提不起真氣來振作精神。\n");
    me->consume_stat("kee", cost);
    me->supplement_stat("gin", sk * 3 / 2);
    message_vision(HIC "$N深吸一口氣﹐將一股真氣導入經脈﹐精神為之一振。\n" NOR, me, 0, 1);
    me->start_busy(1);
    return 1;
}

/* balance：神不到 50 不能用；消耗神 等級/10，精、氣各回復 等級/2；自身停頓 1 回合。 */
int do_balance(object me)
{
    int sk;

    sk = me->query_skill("shadow shift", 1);
    if( me->query_stat("sen") < 50 )
        return notify_fail("你心神渙散﹐調不勻周身的氣息。\n");
    me->consume_stat("sen", sk / 10);
    me->supplement_stat("gin", sk / 2);
    me->supplement_stat("kee", sk / 2);
    message_vision(HIC "$N閉目凝神片刻﹐氣息在周身流轉一圈﹐臉色漸漸緩和過來。\n" NOR, me, 0, 1);
    me->start_busy(1);
    return 1;
}

void remove_fade(object me, mapping bonus)
{
    if( !objectp(me) || !me->query_temp("shadow_shift/fade") ) return;
    foreach(string key, int val in bonus) me->add_temp("apply/" + key, -val);
    me->delete_temp("shadow_shift/fade");
    tell_object(me, HIB "你周身的虛影一一收攏﹐身形又凝成了一個。\n" NOR);
}

/* fade shadow（無影千重）：120 級起；消耗精、神各 100；效果中不能重複；戰鬥中可用。
 * 風火雷冰傷害防禦力各 + 等級、攻擊能力值 + 等級/2、傷害力 + 等級/3、攻勢等級 + 等級/2；
 * 持續 60 tick。 */
int do_fade(object me)
{
    int sk;
    mapping bonus;

    sk = me->query_skill("shadow shift", 1);
    if( sk < FADE_LV )
        return notify_fail("你的移形換影尚未大成﹐還化不出虛影。\n");
    if( me->query_temp("shadow_shift/fade") )
        return notify_fail("你周身已有虛影游移。\n");
    if( me->query_stat("gin") <= FADE_COST || me->query_stat("sen") <= FADE_COST )
        return notify_fail("你精神不濟﹐化不出虛影。\n");

    me->consume_stat("gin", FADE_COST);
    me->consume_stat("sen", FADE_COST);
    bonus = ([
        "armor_vs_fire":      sk,
        "armor_vs_ice":       sk,
        "armor_vs_lightning": sk,
        "armor_vs_wind":      sk,
        "attack":             sk / 2,
        "damage":             sk / 3,
        "intimidate":         sk / 2,
    ]);
    foreach(string key, int val in bonus) me->add_temp("apply/" + key, val);
    me->set_temp("shadow_shift/fade", 1);
    message_vision(HIW "$N身形一晃化作數道虛影﹐虛虛實實交錯游移﹐再也分不清哪一個才是真身。\n" NOR, me, 0, 1);
    call_out("remove_fade", FADE_TICK * 2, me, bonus);
    return 1;
}

varargs int exert_function(object me, string func, object target)
{
    switch(func) {
    case "shadow shift":
        // 只能靠閃躲修練（使用者定案，2026-12-16）：打坐不給經驗。
        tell_object(me, "你依著移形換影的心法調息片刻﹐卻覺這門功夫只有在身法騰挪間才練得起來。\n");
        return 1;
    case "refresh":
        return do_refresh(me);
    case "balance":
        return do_balance(me);
    case "fade shadow":
        return do_fade(me);
    default:
        return notify_fail("移形換影沒有這種功能。\n");
    }
}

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
