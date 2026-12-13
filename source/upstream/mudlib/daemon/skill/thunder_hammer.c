/*---
description: 天雷鎚法（NEW 新版武功寫法）。黑風山寨地牢裡的征西大將軍神將自創的鎚法，
             把印鑑交還給他就會傳授。六招，沒有特殊攻擊、沒有額外加成，
             升級只增加武學之道（使用者指示，2026-12-13）。
             設計見 docs/martial_arts/共通_天雷鎚法.md。
---*/
#include <ansi.h>

inherit "/std/martial_art";

#define SKILL_ID "thunder hammer"

private void create()
{
    seteuid(getuid());

    art_id    = SKILL_ID;
    art_name  = "天雷鎚法";
    art_usage = "blunt";
    art_desc  = "征西大將軍神將在軍中自創的鎚法，大開大闔，"
                + "鎚勢起落如天邊滾雷，一鎚緊似一鎚。";
    art_bonus = 0;

    moves = ({
        ([ "name": "雷動九天", "attack": 5, "defense": 3, "force": 2, "bonus": 5, "damage_type": "瘀傷",
           "action": "$N雙臂一振﹐$w掄起一道圓弧﹐一招「雷動九天」挾著隱隱悶響砸向$n的$l" ]),
        ([ "name": "驚蟄", "attack": 6, "defense": 3, "force": 1, "bonus": 0, "damage_type": "瘀傷",
           "action": "$N踏步欺近﹐鎚頭貼著地面一翻﹐正是「驚蟄」﹐$w自下而上磕向$n的$l" ]),
        ([ "name": "轟雷貫耳", "attack": 5, "defense": 2, "force": 2, "bonus": 5, "damage_type": "瘀傷",
           "action": "$N擰腰轉身使出「轟雷貫耳」﹐$w橫裏一擂﹐呼的一聲直奔$n的$l" ]),
        ([ "name": "疾雷不及", "attack": 7, "defense": 2, "force": 1, "bonus": 0, "damage_type": "瘀傷",
           "action": "$N腳下一錯﹐「疾雷不及」去勢奇快﹐$w鎚影未到﹐勁風已先撲上$n的$l" ]),
        ([ "name": "悶雷滾地", "attack": 5, "defense": 3, "force": 1, "bonus": 5, "damage_type": "瘀傷",
           "action": "$N矮身沉膝﹐$w貼地橫掃而出﹐這一式「悶雷滾地」直捲$n的$l" ]),
        ([ "name": "天雷落", "attack": 4, "defense": 2, "force": 2, "bonus": 10, "damage_type": "瘀傷",
           "action": "$N把全身勁力灌注在$w上﹐一記「天雷落」當頭夯下﹐勢如雷霆般轟向$n的$l" ]),
    });

    art_entry_msg = "你終於練成了天雷鎚法﹐鎚勢起落之間﹐隱隱有雷聲滾動。\n";

    /* 沒有武術造詣；每級只給武學之道 等級 × 10（使用者指示：純粹增加武學之道）。 */
    ma_coef  = 0;
    mm_start = 1;
    mm_minus = 0;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon(SKILL_ID);
    setup();
}

/* 單手鎚、雙握鎚都可以。 */
int valid_enable(string usage)
{
    return usage == "blunt" || usage == "twohanded blunt";
}
