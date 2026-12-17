/*---
description: 鷹爪功（NEW 新版武功寫法）。隱教主力徒手武功，六招爪技，意象取猛禽盤旋、
             斂翅、俯衝、攫拿（敘述不用「鷹」字）。120 級起戰鬥中 perform eagle claw:soar
             施展「搏空之勢」。與移形換影同時運起時，戰鬥中可直接背刺（combat_backstab()，
             由 cmds/std/backstab.c 交過來）。設計見 docs/martial_arts/隱教_門派設計.md。
---*/
#include <ansi.h>

inherit "/std/martial_art";

#define FACTION     "thief.yin"
#define SOAR_LEVEL  120     // 搏空之勢
#define SOAR_COST   80      // 精、氣、神各 80（使用者定案，2026-12-16）
#define QB_FATIGUE  3       // 戰中背刺每次疲勞 +3
#define QB_MAX_FAT  50      // 疲勞高於 50 不能用
#define QB_BUSY     2       // 失敗自身停頓 2 回合（對手不反擊，使用者定案 2026-12-16）

private void create()
{
    seteuid(getuid());

    art_id    = "eagle claw";
    art_name  = "鷹爪功";
    art_usage = "unarmed";
    art_desc  = "隱教的看家爪功，十指如鉤，出手時或盤旋游走、或凌空撲落，"
                + "專拿對手的要害。";
    art_bonus = 0;

    /* 強度比照門派徒手黑山八卦掌（平均命中 6.2、防守 3.8、內力 2.8、傷害 +7.5%）。 */
    moves = ({
        ([ "name": "盤空尋蹤", "lvl": 0,  "attack": 7, "defense": 4, "force": 2, "bonus": 0,  "damage_type": "抓傷",
           "action": "$N雙臂微張繞著$n緩緩游走﹐一招「盤空尋蹤」右爪倏地探出扣向$n的$l" ]),
        ([ "name": "斂翅俯擊", "lvl": 0,  "attack": 6, "defense": 5, "force": 2, "bonus": 5,  "damage_type": "抓傷",
           "action": "$N身形陡然一沉﹐正是「斂翅俯擊」五指如鉤自上而下抓落$n的$l" ]),
        ([ "name": "振羽裂雲", "lvl": 20, "attack": 6, "defense": 4, "force": 3, "bonus": 10, "damage_type": "抓傷",
           "action": "$N雙臂一振騰身而起﹐使出「振羽裂雲」左爪凌空撕向$n的$l" ]),
        ([ "name": "迴風攫兔", "lvl": 40, "attack": 6, "defense": 4, "force": 3, "bonus": 5,  "damage_type": "抓傷",
           "action": "$N掠過$n身側驀地迴身﹐「迴風攫兔」反手一爪拿向$n的$l" ]),
        ([ "name": "孤啄千仞", "lvl": 60, "attack": 6, "defense": 3, "force": 3, "bonus": 10, "damage_type": "刺傷",
           "action": "$N駢指如喙疾探而出﹐一記「孤啄千仞」直插$n的$l" ]),
        ([ "name": "搏天掏心", "lvl": 80, "attack": 6, "defense": 3, "force": 4, "bonus": 15, "damage_type": "內傷",
           "action": "$N足尖一點凌空翻落﹐雙爪一前一後﹐「搏天掏心」直掏$n的$l" ]),
    });

    art_entry     = 20;
    art_entry_msg = "你終於練成了鷹爪功﹐十指屈伸之間隱隱已有搏擊長空之勢。\n";
    level_msgs = ([
        SOAR_LEVEL: "你領悟了鷹爪功的精要【搏空之勢】﹗\n",
    ]);

    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("eagle claw");
    setup();
}

/* 學習條件：隱教弟子（與小孚遊功無關，使用者定案，2026-12-16）。 */
int valid_learn(object me)
{
    if( !is_faction(me, FACTION) )
        return notify_fail("你不是隱教弟子﹐無從修練鷹爪功。\n");
    return 1;
}

/* 手上沒拿兵器。 */
int bare_handed(object me)
{
    mapping weapon = me->query_temp("weapon");
    return !mapp(weapon) || !sizeof(weapon);
}

/* 目前交手的對象：指定的目標（要正在交手）或任一個敵人。 */
object pick_target(object me, object target)
{
    object *enemy;

    if( objectp(target) ) return me->is_fighting(target) ? target : 0;
    enemy = me->query_enemy();
    if( !arrayp(enemy) ) return 0;
    enemy -= ({ 0 });
    return sizeof(enemy) ? enemy[random(sizeof(enemy))] : 0;
}

// ------------------------------------------------------------------
// 搏空之勢：120 級起；消耗精、氣、神各 80；
// 防禦力 + 等級/2、警覺性 + 等級 × 2、行動力 + 等級；持續 等級/2 tick；
// 效果中不能重複；施展後自身停頓 1 回合。
// ------------------------------------------------------------------

void remove_soar(object me, mapping bonus)
{
    if( !objectp(me) || !me->query_temp("eagle_claw/soar") ) return;
    foreach(string key, int val in bonus) me->add_temp("apply/" + key, -val);
    me->delete_temp("eagle_claw/soar");
    tell_object(me, HIY "你雙臂一收﹐凌空搏擊的氣勢漸漸散去。\n" NOR);
}

int do_soar(object me, object victim)
{
    int sk;
    mapping bonus;

    sk = me->query_skill("eagle claw", 1);
    if( sk < SOAR_LEVEL )
        return notify_fail("你的鷹爪功火候未到﹐還使不出搏空之勢。\n");
    if( me->query_temp("eagle_claw/soar") )
        return notify_fail("你正蓄著搏空之勢﹐不必再催。\n");
    if( me->query_stat("gin") <= SOAR_COST || me->query_stat("kee") <= SOAR_COST
    ||  me->query_stat("sen") <= SOAR_COST )
        return notify_fail("你精神體力都已不濟﹐蓄不起搏空之勢。\n");

    me->consume_stat("gin", SOAR_COST);
    me->consume_stat("kee", SOAR_COST);
    me->consume_stat("sen", SOAR_COST);
    bonus = ([
        "armor":    sk / 2,
        "awarness": sk * 2,
        "move":     sk,
    ]);
    foreach(string key, int val in bonus) me->add_temp("apply/" + key, val);
    me->set_temp("eagle_claw/soar", 1);
    message_vision(HIY "$N雙臂緩緩張開﹐身形微弓如凌空盤旋﹐一雙眼睛死死盯住了$n的破綻。\n" NOR, me, victim);
    call_out("remove_soar", (sk / 2) * 2, me, bonus);
    me->start_busy(1);
    return 1;
}

int perform_action(object me, string act, object target)
{
    object victim;

    if( act != "soar" )
        return notify_fail("鷹爪功沒有這種絕招。\n");
    if( me->skill_mapped("unarmed") != "eagle claw" )
        return notify_fail("你沒有運起鷹爪功。\n");
    if( !bare_handed(me) )
        return notify_fail("你得空著雙手才能施展搏空之勢。\n");
    if( !objectp(victim = pick_target(me, target)) )
        return notify_fail("你並未與這個人交手。\n");
    return do_soar(me, victim);
}

// ------------------------------------------------------------------
// 戰中快速背刺（俗稱快 b，使用者定案，2026-12-16）。
// 條件：鷹爪功在徒手、移形換影同時在內功與閃躲、空手、正在和目標交手、疲勞不高於 50。
// 只擲一次被發現：2 × (身法 + 背刺技能) 對上 對手警覺性 + random(對手目前的精)。
// 失敗：自身停頓 3 回合，對手不反擊。
// 成功：一擊（攻擊 + bonus×3/4、傷害 + bonus×3/8，命中與傷害都只比原本背刺小降 1/4，使用者定案 2026-12-16；bonus = 10 + 背刺 + 2 × 殺手本能）；
//       random(對手防守能力) < 殺手本能 時再追兩擊，加成相同。
// 不給背刺、殺手本能經驗，也不算重大惡行。
// backstab.c 在呼叫前已檢查過：不忙碌、目標在場且是人物、可以戰鬥、背刺已 enable。
// ------------------------------------------------------------------

int can_combat_backstab(object me)
{
    return objectp(me)
        && me->skill_mapped("unarmed") == "eagle claw"
        && me->skill_mapped("force") == "shadow shift"
        && me->skill_mapped("dodge") == "shadow shift"
        && bare_handed(me);
}

int combat_backstab(object me, object victim)
{
    int ability, defend, bonus, atk, dmg, kh;

    if( !can_combat_backstab(me) )
        return notify_fail("你得同時運起鷹爪功與移形換影﹐才能在纏鬥中閃身偷襲。\n");
    // 還得正在凝神戒備（使用者定案，2026-12-17，同瑯夷派快 b）。
    if( !mapp(me->query_condition("concentrate")) )
        return notify_fail("你心神未凝﹐看不準閃身偷襲的時機。\n");
    if( !objectp(victim) || !living(victim) || !me->is_fighting(victim) )
        return notify_fail("你並未與這個人交手。\n");
    if( me->query_stat("fatigue") > QB_MAX_FAT )
        return notify_fail("你氣息紊亂﹐身法已跟不上心意。\n");

    me->supplement_stat("fatigue", QB_FATIGUE);

    ability = 2 * (me->query_attr("dex") + me->query_skill("backstab"));
    defend  = victim->query_ability("awarness") + random(victim->query_stat("gin"));
    if( defend > ability ) {
        message_vision(HIY "\n$N發現$n在$P背後想偷施暗算！\n" NOR, victim, me);
        tell_object(me, HIR "\n糟糕！被發現了！\n\n" NOR);
        me->start_busy(QB_BUSY);
        return 1;
    }

    message_vision(HIY "\n$N從$n的背後一躍而出，喝道：「去死吧！"
            + victim->rank("rude") + "！」\n\n" NOR, me, victim);
    tell_object(victim, "不妙！你被" + me->name() + "從後面偷襲了！\n");

    kh = me->query_skill("killerhood");
    bonus = 10 + me->query_skill("backstab") + 2 * kh;
    atk = bonus * 3 / 4;
    dmg = bonus * 3 / 8;

    me->add_temp("apply/attack", atk);
    me->add_temp("apply/damage", dmg);
    catch( me->attack(victim) );
    if( objectp(victim) && living(victim) && objectp(me)
    &&  environment(victim) == environment(me)
    &&  random(victim->query_ability("defense")) < kh ) {
        message_vision(HIY "$N偷襲$n得手，見$p一時反應不過來，臉露獰笑"
                    "，老實不客氣地往前進逼一步。\n" NOR, me, victim);
        catch( me->attack(victim) );
        if( objectp(victim) && objectp(me) && environment(victim) == environment(me) )
            catch( me->attack(victim) );
    }
    if( objectp(me) ) {
        me->add_temp("apply/attack", -atk);
        me->add_temp("apply/damage", -dmg);
    }
    return 1;
}
