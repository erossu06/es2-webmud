/*---
description: 女兒村匕法【正吞】（NEW 新版武功寫法）。女盜賊專屬的右手匕法，四招一學就全會；
             打中後有機會以刃尖點中要穴，讓對手停頓一回合（機率看正吞等級與雙方行動力）。
             青邪宮女兒村弟子語小梅傳授（解謎），與【反咬】同時學會。
             設計見 docs/martial_arts/盜賊_女兒村匕法.md。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define HOLD_BASE   34   // 雙方行動力相當、正吞 200 時的定身機率 (%)
#define HOLD_MAX    40   // 定身機率上限 (%)

private void create()
{
    seteuid(getuid());

    art_id    = "rightdagger";
    art_name  = "女兒村匕法【正吞】";
    art_usage = "dagger";
    art_desc  = "女兒村的姑娘們出門防身用的右手匕法，身段輕盈俏皮，"
                + "一嗔一笑之間匕尖已經吞到眼前，還能順手點中要穴叫人動彈不得。";
    art_bonus = 25;
    art_name_color = HIM;   // 招名粉紫色

    /* 四招一學就全會（使用者指示，2026-12-17）。 */
    moves = ({
        ([ "name": "甩辮回眸", "attack": 9, "defense": 2, "force": 1, "bonus": 0, "damage_type": "刺傷",
           "action": "$N俏皮地把髮辮往肩後一甩﹐回眸一招「甩辮回眸」﹐右手$w直吞$n的$l" ]),
        ([ "name": "旋裙踮步", "attack": 8, "defense": 3, "force": 1, "bonus": 5, "damage_type": "刺傷",
           "action": "$N踮起腳尖輕輕一轉﹐裙角飛揚間使出「旋裙踮步」﹐$w刺向$n的$l" ]),
        ([ "name": "掩口輕笑", "attack": 10, "defense": 2, "force": 1, "bonus": 0, "damage_type": "刺傷",
           "action": "$N掩著嘴咯咯輕笑﹐右手卻悄悄遞出「掩口輕笑」﹐$w直戳$n的$l" ]),
        ([ "name": "雀躍前撲", "attack": 9, "defense": 2, "force": 2, "bonus": 5, "damage_type": "刺傷",
           "action": "$N像隻小雀兒般往前一蹦﹐使出「雀躍前撲」﹐右手$w吞向$n的$l" ]),
    });

    art_entry_msg = "你終於練成了「女兒村匕法【正吞】」。\n";

    /* 每級武術造詣 等級 × 10；30 級起武學之道 (等級 - 29) × 10。 */
    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("rightdagger");
    setup();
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

/* 定身機率 (%)：34 × 正吞等級 ÷ 200 × 自己的行動力 ÷ 對手的行動力，最高 40%。 */
int hold_chance(object me, object opponent)
{
    int my_move, op_move, c;

    if( !objectp(me) || !objectp(opponent) ) return 0;
    my_move = me->query_ability("move");
    op_move = opponent->query_ability("move");
    if( my_move < 1 ) return 0;
    if( op_move < 1 ) op_move = 1;
    c = HOLD_BASE * me->query_skill(art_id, 1) * my_move / (200 * op_move);
    return c > HOLD_MAX ? HOLD_MAX : c;
}

/* 定身：打中並造成傷害後判定，對手停頓一回合；對手已在停頓中就不判定。 */
void after_strike(object me, object opponent, object weapon, mapping m, int damage)
{
    if( !objectp(opponent) || damage <= 0 || opponent->is_busy() ) return;
    if( !living(opponent) ) return;
    if( random(100) >= hold_chance(me, opponent) ) return;
    message_vision(HIM "$N嘻嘻一笑﹐刃尖在$n要穴上輕輕一點﹐$n半身一麻動彈不得。\n" NOR,
        me, opponent, 1);
    opponent->start_busy(1);
}
