/*---
description: 強化之術（enhance）。劍甲門的法術類技能，安裝在 magic
             （enable magic with enhance），以 conjure 施展銀咒（silver mark）、
             金咒（gold mark），重新隨機決定武器的傷害力。
design: docs/martial_arts/劍甲門_強化之術.md（2026-11-14）
note: 單手與副手只抽一次、共用同一組素質；雙手另外抽（2026-12-13）。
      兩種咒每次都消耗 20 點神，金咒另付 2.5 兩黃金；金咒不會損毀武器、不給技能經驗。
      銀咒非獨一無二的武器有機會損毀，機率 50% - 靈性/4 - 技能/5，最低 10%。
      銀咒的技能經驗用標準悟性公式（COMBAT_D->int_formula_exp）。
---*/

#include <ansi.h>
#include <combat.h>

inherit SKILL;

#define SKILL_ID    "enhance"
#define SEN_COST    20
#define GOLD_COST   25000      // 2.5 兩黃金（1 兩黃金 = 10000 文）
#define MIN_BREAK   10         // 損毀機率下限（％）

// 各類武器的強度上限：({ 傷害下限最高, 傷害上限最高, 力量修正上限(%), 乘數等級上限 })
private mapping limits = ([
    "axe":               ({ 15, 135, 200, 5 }),
    "secondhand axe":    ({ 15, 135, 200, 5 }),
    "blade":             ({ 14, 110, 200, 4 }),
    "secondhand blade":  ({ 14, 110, 200, 4 }),
    "blunt":             ({ 16, 100, 300, 6 }),
    "secondhand blunt":  ({ 16, 100, 300, 6 }),
    "dagger":            ({ 18,  75, 100, 3 }),
    "secondhand dagger": ({ 18,  75, 100, 3 }),
    "needle":            ({ 18,  75, 100, 3 }),
    "secondhand needle": ({ 18,  75, 100, 3 }),
    "sword":             ({ 15, 110, 150, 5 }),
    "secondhand sword":  ({ 15, 110, 150, 5 }),
    "twohanded axe":     ({ 15, 260, 300, 5 }),
    "twohanded blade":   ({ 14, 210, 300, 4 }),
    "twohanded blunt":   ({ 16, 190, 450, 6 }),
    "twohanded pike":    ({ 26, 176, 150, 6 }),
    "twohanded staff":   ({ 14, 158, 375, 4 }),
    "twohanded sword":   ({ 15, 210, 225, 5 }),
    "whip":              ({ 26, 110, 100, 6 }),
]);

void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon(SKILL_ID);
}

string type() { return "magic"; }

int valid_enable(string usage) { return usage == "magic"; }

// 銀咒損毀機率（％）：50 - 靈性/4 - 技能/5，最低 10。
int break_chance(object me)
{
    int chance;

    chance = 50 - me->query_attr("spi") / 4 - me->query_skill(SKILL_ID, 1) / 5;
    if( chance < MIN_BREAK ) chance = MIN_BREAK;
    return chance;
}

// 重骰一種武器技能的傷害力。顯示的傷害力為 下限＝roll＋乘數、上限＝roll＋乘數×range，
// 先抽乘數與下限，再反推 roll，最後在不超過上限的範圍內抽 range。
private class damage_parameter reroll(int *lim)
{
    class damage_parameter dp;
    int x, low, r, ymax;

    x = 1 + random(lim[3]);
    low = 1 + random(lim[0]);
    r = low - x;
    ymax = (lim[1] - r) / x;
    if( ymax < 1 ) ymax = 1;

    dp = new(class damage_parameter);
    dp->multipler = x;
    dp->range = 1 + random(ymax);
    dp->roll = r;
    dp->bonus = 1 + random(lim[2]);
    return dp;
}

// 這件東西是不是武器：有傷害力設定，而且至少有一種技能在強度表裡。
private int is_weapon(object ob)
{
    mapping dmg;
    string sk;

    dmg = ob->query("damage");
    if( !mapp(dmg) ) return 0;
    foreach(sk in keys(dmg))
        if( !undefinedp(limits[sk]) ) return 1;
    return 0;
}

// 顯示強化後的傷害力：單手與副手共用一行，雙手另一行（2026-12-13）。
private void report_damage(object me, object ob)
{
    mapping dmg = ob->query("damage");
    class damage_parameter dp;
    string sk, label, *lines = ({});

    foreach(sk in sort_array(keys(dmg), 1)) {
        if( undefinedp(limits[sk]) || !classp(dp = dmg[sk]) ) continue;
        if( sk[0..10] == "secondhand " ) {
            if( !undefinedp(dmg[sk[11..]]) ) continue;
            label = "副手";
        } else if( sk[0..9] == "twohanded " ) label = "雙手";
        else label = undefinedp(dmg["secondhand " + sk]) ? "單手" : "單手、副手";
        lines += ({ sprintf("　%s：傷害力 %d - %d（力量修正 %d%%，乘數等級 %d）\n", label,
            dp->roll + dp->multipler, dp->roll + dp->multipler * dp->range,
            dp->bonus, dp->multipler) });
    }
    if( !sizeof(lines) ) return;
    tell_object(me, ob->query("name") + "的品質變了：\n" + implode(lines, ""));
}

int conjure_magic(object me, string spell, object target)
{
    string cname, name, sk;
    int gold;
    mapping dmg;
    class damage_parameter dp;

    if( spell == "silver_mark" ) { cname = "銀咒"; gold = 0; }
    else if( spell == "gold_mark" ) { cname = "金咒"; gold = 1; }
    else return notify_fail("強化之術沒有這種法術。\n");

    if( !objectp(target) )
        return notify_fail("指令格式﹕conjure " + replace_string(spell, "_", " ")
            + " on <武器>\n");

    if( environment(target) != me || !is_weapon(target) )
        return notify_fail(gender_self(me) + "所施展的" + cname + "，只能施用在身上的兵刃上。\n");

    if( me->query_stat("sen") < SEN_COST )
        return notify_fail(gender_self(me) + "的「神」不足以施展這個法術。\n");
    if( gold && !me->can_afford(GOLD_COST) )
        return notify_fail(gender_self(me) + "身上的黃金不夠施展金咒。\n");

    me->consume_stat("sen", SEN_COST);
    if( gold ) me->pay_money(GOLD_COST);

    name = target->query("name");
    // 顏色（使用者指示，2026-12-09）：強化之術暗紫、金咒亮黃、銀咒亮黑，其餘照預設色。
    // 顏色代碼會被斷行程式算進寬度，這句不自動斷行（整句不到 70 格）。
    message_vision("$N手捏法訣，對著" + name + "唸動" + MAG "強化之術" NOR "中的「"
        + (gold ? HIY : HIK) + cname + NOR "」。\n", me, 0, 1);

    // 重骰（使用者指示，2026-12-13）：同一件武器拿主手或副手素質必須相同，
    // 所以單手與副手只抽一次、共用同一組；雙手另外抽（雙手本來就可以不同）。
    // 只能拿副手的武器（沒有單手那組）才單獨抽副手。
    dmg = target->query("damage");
    foreach(sk in keys(dmg)) {
        if( undefinedp(limits[sk]) ) continue;
        if( sk[0..10] == "secondhand " && !undefinedp(dmg[sk[11..]]) ) continue;
        dp = reroll(limits[sk]);
        target->set("damage/" + sk, dp);
        if( !undefinedp(dmg["secondhand " + sk]) )
            target->set("damage/secondhand " + sk, dp);
    }
    report_damage(me, target);

    if( gold ) return 1;

    // 銀咒：非獨一無二的武器有機會損毀；經驗用標準悟性公式。
    if( userp(me) )
        me->improve_skill_exact(SKILL_ID, COMBAT_D->int_formula_exp(me));
    if( !function_exists("create_replica", target) && random(100) < break_chance(me) ) {
        if( target->query("equipped") ) target->unequip();
        tell_object(me, name + "承受不住法力，碎裂成片片廢鐵。\n");
        destruct(target);
    }
    return 1;
}
