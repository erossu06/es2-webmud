/*---
description: 女兒村匕法【反咬】（NEW 新版武功寫法）。女盜賊專屬的左手反握匕法，四招一學就全會；
             可 enable 在左手錐法與招架。enable 在招架、左手拿著匕首時，格擋力道上限提高
             100%～200%（反咬等級 0 時 ×2，200 時 ×3）。
             青邪宮女兒村弟子語小梅傳授（解謎），與【正吞】同時學會。
             設計見 docs/martial_arts/盜賊_女兒村匕法.md。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

private void create()
{
    seteuid(getuid());

    art_id    = "leftdagger";
    art_name  = "女兒村匕法【反咬】";
    art_usage = "secondhand dagger";
    art_desc  = "女兒村的姑娘們左手反握匕首的功夫，看似撒嬌討饒﹐回身就是一口；"
                + "反握的匕首貼著腕底，最擅長架住對手的兵刃。";
    art_bonus = 25;
    art_name_color = HIM;   // 招名粉紫色

    /* 四招一學就全會（使用者指示，2026-12-17）。 */
    moves = ({
        ([ "name": "吐舌回身", "attack": 9, "defense": 3, "force": 1, "bonus": 0, "damage_type": "割傷",
           "action": "$N朝$n俏皮地吐了吐舌頭﹐「吐舌回身」轉身之際﹐左手$w反咬$n的$l" ]),
        ([ "name": "眨眼斜劃", "attack": 8, "defense": 4, "force": 1, "bonus": 5, "damage_type": "割傷",
           "action": "$N眨了眨眼睛似要討饒﹐左手$w卻一招「眨眼斜劃」反削$n的$l" ]),
        ([ "name": "跺腳嬌嗔", "attack": 10, "defense": 3, "force": 1, "bonus": 0, "damage_type": "割傷",
           "action": "$N嬌嗔地一跺腳﹐「跺腳嬌嗔」身子順勢一扭﹐反握的$w咬向$n的$l" ]),
        ([ "name": "後翻輕落", "attack": 9, "defense": 3, "force": 1, "bonus": 5, "damage_type": "刺傷",
           "action": "$N腰肢一彎向後翻了個筋斗﹐輕巧落地時一招「後翻輕落」﹐左手$w倒刺$n的$l" ]),
    });

    art_entry_msg = "你終於練成了「女兒村匕法【反咬】」。\n";

    /* 每級武術造詣 等級 × 10；30 級起武學之道 (等級 - 29) × 10。 */
    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("leftdagger");
    setup();
}

int valid_enable(string usage)
{
    return usage == "secondhand dagger" || usage == "parry";
}

/* 學習條件：女盜賊。 */
int valid_learn(object me)
{
    if( me->query_class() != "thief" )
        return notify_fail("女兒村的匕法走的是江湖暗門的路數﹐你的根柢不對﹐練不來。\n");
    if( me->query("gender") != "female" )
        return notify_fail("女兒村的匕法只傳女兒家﹐你練不來。\n");
    return 1;
}

/* 左手拿著匕首（左手錐法）時才傳回那把匕首。 */
object left_dagger(object me)
{
    object w = me->query_temp("weapon/secondhand dagger");
    return (objectp(w) && environment(w) == me) ? w : 0;
}

/* 格擋力道上限的倍率：左手拿匕首時 ×2～×3。系統只收整數倍率，
 * 所以每一刀以「反咬等級 ÷ 200」的機率給 ×3、其餘給 ×2，平均是 ×(2 + 等級 ÷ 200)。
 * 沒拿匕首時不加成。 */
int parry_multiplier(object me)
{
    if( !left_dagger(me) ) return 1;
    return random(200) < me->query_skill(art_id, 1) ? 3 : 2;
}

/* 對方是否拿著兵器。 */
private int armed(object who)
{
    mapping w;

    if( !objectp(who) || !mapp(w = who->query_temp("weapon")) ) return 0;
    foreach(mixed ob in values(w))
        if( objectp(ob) && environment(ob) == who ) return 1;
    return 0;
}

/* 招架敘述（$n 是招架者，$N 是攻擊者）。 */
string parry_message(object me, object attacker, int full)
{
    object w = left_dagger(me);
    string wn = objectp(w) ? w->name() : "匕首";

    if( full )
        return "$n腰肢一擰﹐" + wn + "的刃根卡住$N的來勢﹐這一擊整個被架在半空";
    if( armed(attacker) )
        return "$n「哎呀」一聲往後一縮﹐左手" + wn + "反扣﹐刃背恰恰架住$N的兵刃";
    return "$n皓腕一沉﹐反握的" + wn + "斜斜壓住$N的手腕";
}
