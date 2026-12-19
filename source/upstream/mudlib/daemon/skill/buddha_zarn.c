/*---
description: 慈顏除障手（NEW 新版武功寫法）。共通徒手掌法，由八穴鬼徑氣穴房的二念老僧
             以「一跪一掌之諾」傳授；佛門掌法，慈悲與金剛霹靂手段兼具。
             特攻「碎骨痛心打」（100 級起）與「多羅葉掌」（120 級起）都是自動觸發。
             設計見 docs/martial_arts/共通_慈顏除障手.md。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define SMASH_LEVEL    100   // 碎骨痛心打
#define SMASH_CHANCE    15   // 每次出招 15%（使用者定案，2026-12-13）
#define SMASH_PCT      150   // 傷害 150%
#define LEAF_LEVEL     120   // 多羅葉掌
#define LEAF_PCT_MIN    25   // 每一掌 25%～37%（使用者定案，2026-12-13）
#define LEAF_PCT_MAX    37
#define LEAF_MAX         6   // 多羅葉掌一次最多 6 掌（使用者定案，2026-12-12）

private void create()
{
    seteuid(getuid());

    art_id    = "buddha_zarn";
    art_name  = "慈顏除障手";
    art_usage = "unarmed";
    art_desc  = "清境寺住持二念老僧的佛門掌法。出手時拈花低誦、慈容滿面，"
                + "轉眼卻能怒目降魔，慈悲與霹靂只在一念之間。";
    art_bonus = 0;
    art_name_color = HIY;   // 招名黃字（使用者定案，2026-12-11）

    moves = ({
        ([ "name": "拈花問心", "lvl": 0,  "attack": 7, "defense": 4, "force": 2, "bonus": 10, "damage_type": "瘀傷",
           "action": "$N左手拈花面含微笑﹐一招「拈花問心」右掌悄然按向$n的$l" ]),
        ([ "name": "梵音渡厄", "lvl": 0,  "attack": 6, "defense": 5, "force": 2, "bonus": 10, "damage_type": "瘀傷",
           "action": "$N低誦梵唄雙手合十﹐左掌輕輕一推﹐「梵音渡厄」直印$n的$l" ]),
        ([ "name": "步步生蓮", "lvl": 20, "attack": 6, "defense": 4, "force": 3, "bonus": 15, "damage_type": "瘀傷",
           "action": "$N足踏蓮台方位﹐使出「步步生蓮」雙掌如花瓣層層綻開﹐穿向$n的$l" ]),
        ([ "name": "怒目降魔", "lvl": 40, "attack": 6, "defense": 3, "force": 3, "bonus": 25, "damage_type": "內傷",
           "action": "$N雙目陡睜如金剛現相﹐「怒目降魔」一記重掌當頭劈向$n的$l" ]),
        ([ "name": "佛也發火", "lvl": 60, "attack": 6, "defense": 3, "force": 3, "bonus": 25, "damage_type": "內傷",
           "action": "$N低宣一聲佛號﹐掌勢卻陡然轉厲﹐正是「佛也發火」迎面切向$n的$l" ]),
        ([ "name": "醍醐灌頂", "lvl": 80, "attack": 6, "defense": 3, "force": 2, "bonus": 25, "damage_type": "內傷",
           "action": "$N縱身而起口誦真言﹐單掌居高臨下拍落﹐一式「醍醐灌頂」罩住$n的$l" ]),
    });

    /* 學成：從二念老僧那裡得到入門（0 級），累積到 25 級門檻時練成（舊站紀錄）。 */
    art_entry        = 25;
    art_entry_reward = 1;
    art_entry_msg    = "你終於練成了慈顏除障手﹐掌下慈悲與霹靂只在一念之間。\n";
    level_msgs = ([
        SMASH_LEVEL: "你領悟了慈顏除障手的金剛手段【碎骨痛心打】﹗\n",
        LEAF_LEVEL:  "你領悟了慈顏除障手的精義【多羅葉掌】﹗\n",
    ]);

    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("buddha_zarn");
    setup();
}

/* 學習條件：男性、氣的上限 120 以上、慧根 24 以上（含裝備加成）；不分種族、職業。
 * 只能從二念老僧的「一跪一掌之諾」學到。 */
int valid_learn(object me)
{
    if( me->query("gender") != "male" )
        return notify_fail("慈顏除障手只傳男子。\n");
    if( me->query_stat_maximum("kee") < 120 )
        return notify_fail("你的根基尚淺﹐還承受不住慈顏除障手的掌力。\n");
    if( me->query_attr("wis") < 24 )
        return notify_fail("你的慧根未足﹐參不透慈顏除障手的佛理。\n");
    return 1;
}

int can_follow(object me, object opponent)
{
    return objectp(me) && objectp(opponent) && living(me)
        && environment(me) == environment(opponent);
}

/* 碎骨痛心打：整句亮紅，招名白字、字與字之間空一格（使用者定案，2026-12-11）。 */
mapping smash_move()
{
    return ([
        "attack": 6, "defense": 3, "force": 3, "bonus": 0, "damage_type": "內傷",
        "action": HIR "$N臉上慈容倏地一斂﹐" HIW "「碎 骨 痛 心 打」" HIR "挾著金剛之怒轟向$n的$l" NOR,
    ]);
}

/* 多羅葉掌：連出 1 ＋ random(慧根 ÷ 6 ＋ 1) 掌，最多 6 掌；每一掌可以閃躲、不能招架，防具照樣減傷，
 * 傷害是平常一掌基礎傷害的 25%～37%；每一掌不耗精（使用者定案，2026-12-13）。
 * 敘述：先空一行，HIG 起手句一行；之後打幾掌就接幾行對手的體力狀態（使用者定案，2026-12-11）。 */
void do_leaf_palms(object me, object opponent, object weapon)
{
    int i, n;
    mapping m;

    n = 1 + random(me->query_attr("wis") / 6 + 1);
    if( n > LEAF_MAX ) n = LEAF_MAX;
    message_vision("\n" HIG "$N雙掌合十復又一分﹐使出慈顏除障手的絕學「多羅葉掌」！\n" NOR, me, opponent, 1);
    for( i = 0; i < n; i++ ) {
        if( !can_follow(me, opponent) ) break;
        m = ([ "attack": 6, "defense": 3, "force": 2, "bonus": 0, "damage_type": "瘀傷",
               "action": "" ]);
        special_hit(me, opponent, weapon, m,
            LEAF_PCT_MIN + random(LEAF_PCT_MAX - LEAF_PCT_MIN + 1), 0,
            HIT_NO_PARRY | HIT_SILENT);
        if( objectp(opponent) ) show_status(opponent, kee_ratio(opponent));
    }
}

/* 多羅葉掌的觸發：打中之後有（慧根）% 的機會觸發（使用者定案，2026-12-13）。 */
int leaf_triggered(object me, object opponent)
{
    if( me->query_skill(art_id, 1) < LEAF_LEVEL ) return 0;
    return random(100) < me->query_attr("wis");
}

void attack_using(object me, object opponent, object weapon)
{
    mapping m;
    int damage;

    if( !opponent ) return;
    if( !objectp(weapon) ) weapon = 0;

    /* 特別調整（目前只有恨無敵 /d/snow/npc/vicch.c，使用者指定，2026-12-19）：
     * 人物設了 buddha_zarn/leaf_chance 與 buddha_zarn/smash_chance 時，兩種特攻各自獨立擲骰，
     * 多羅葉掌不必先打中；同一次出招兩個都中，多羅葉掌優先（這一招就不出碎骨痛心打）。
     * 玩家與其他人物不設這兩個值，照下面原本的規則。 */
    if( me->query("buddha_zarn/leaf_chance") || me->query("buddha_zarn/smash_chance") ) {
        int leaf = me->query_skill(art_id, 1) >= LEAF_LEVEL
                   && random(100) < me->query("buddha_zarn/leaf_chance");
        int smash = me->query_skill(art_id, 1) >= SMASH_LEVEL
                    && random(100) < me->query("buddha_zarn/smash_chance");

        if( smash && !leaf ) {
            special_hit(me, opponent, weapon, smash_move(), SMASH_PCT);
            return;
        }
        m = pick_move(me);
        COMBAT_D->fight(me, opponent, art_id, make_action(m, 100), weapon);
        if( leaf && can_follow(me, opponent) )
            do_leaf_palms(me, opponent, weapon);
        return;
    }

    /* 碎骨痛心打：100 級起，每次出招 15%，觸發與否和打不打得中無關；照常可閃躲、招架。 */
    if( me->query_skill(art_id, 1) >= SMASH_LEVEL && random(100) < SMASH_CHANCE ) {
        m = smash_move();
        damage = special_hit(me, opponent, weapon, m, SMASH_PCT);
    } else {
        m = pick_move(me);
        damage = COMBAT_D->fight(me, opponent, art_id, make_action(m, 100), weapon);
    }

    if( damage > 0 && can_follow(me, opponent) && leaf_triggered(me, opponent) )
        do_leaf_palms(me, opponent, weapon);
}
