// cast.c

#include <skill.h>

inherit F_CLEAN_UP;

int is_usage(string skill);
int perform_by_usage(object me, string usage, string act, object target);
int perform_by_art(object me, string art, string act, object target);

int main(object me, string arg)
{
    string martial_skill, act, trg;
    object target;

    if( me->is_busy() )
        return notify_fail("你現在沒有空﹗\n");
    
    if( environment(me)->query("no_fight") )
	return notify_fail("這裡不准戰鬥。\n");

    if( !me->is_fighting())
	return notify_fail("你必須在戰鬥中才能使用絕招！\n");

    if( !arg ) return notify_fail("指令格式﹕perform <技能:絕招> on <目標>\n");
    
    if( sscanf( arg, "%s:%s on %s", martial_skill, act, trg) != 3
    &&	sscanf( arg, "%s:%s", martial_skill, act) != 2 )
        return notify_fail("指令格式﹕perform <技能.絕招> [on <目標>]\n");
    
    if( trg ) {
        target = present(trg, environment(me));
        if( !target ) return notify_fail("你要對誰使用招式？\n");
        if( !living(target) ) return notify_fail("你可以直接宰了這個昏迷不醒的傢伙，不需要用絕招。\n");
    }

    // 先判斷施展的技能屬於哪一類，再決定要檢查什麼、說什麼（使用者指示，2026-12-16）：
    //   1. 技能種類（perform sword:xxx、perform dodge:xxx）：交給目前運用在該種類上的武功；
    //      只有兵器類的種類才要求手上有對應的兵器。
    //   2. 武功名稱（perform butterfly-steps:disappear、perform chin_staff:crazy）：
    //      這門武功要運用在某個種類上；要不要拿武器由武功自己判斷。
    if( is_usage(martial_skill) )
        return perform_by_usage(me, martial_skill, act, target);

    return perform_by_art(me, martial_skill, act, target);
}

// 兵器類的技能種類：施展這些種類的絕招，手上要有對應的兵器。
private string *weapon_usages = ({
    "blade", "twohanded blade", "secondhand blade",
    "sword", "twohanded sword", "secondhand sword",
    "axe", "twohanded axe", "secondhand axe",
    "pike", "twohanded pike", "secondhand pike",
    "staff", "twohanded staff", "secondhand staff",
    "blunt", "twohanded blunt", "secondhand blunt",
    "dagger", "secondhand dagger", "needle", "secondhand needle",
    "whip",
});

// 不需要兵器的技能種類。
private string *other_usages = ({
    "unarmed", "dodge", "parry", "force", "magic", "spells", "strategy",
});

int is_weapon_usage(string usage) { return member_array(usage, weapon_usages) != -1; }

int is_usage(string skill)
{
    return is_weapon_usage(skill) || member_array(skill, other_usages) != -1;
}

// perform <技能種類>:<絕招>
int perform_by_usage(object me, string usage, string act, object target)
{
    string art = me->skill_mapped(usage);

    if( !art || art == usage )
        return notify_fail("你的" + to_chinese(usage) + "並未運用任何特殊武功﹐使不出絕招。\n");

    if( is_weapon_usage(usage) && !me->query_temp("weapon/" + usage) )
        return notify_fail("你手上沒有適合施展" + to_chinese(art) + "的兵器。\n");

    if( !objectp(SKILL_D(art)) || !function_exists("perform_action", SKILL_D(art)) )
        return notify_fail(to_chinese(art) + "沒有可以施展的絕招。\n");

    return SKILL_D(art)->perform_action(me, act, target);
}

// perform <武功>:<絕招>
int perform_by_art(object me, string art, string act, object target)
{
    object ob;

    if( !me->query_skill(art, 1) && !me->query_learn(art) )
        return notify_fail("你並不會這門功夫。\n");

    if( member_array(art, values(me->query_skill_map())) == -1 )
        return notify_fail("你並未運用" + to_chinese(art) + "﹐施展不出它的絕招。\n");

    ob = SKILL_D(art);
    if( !objectp(ob) || !function_exists("perform_action", ob) )
        return notify_fail(to_chinese(art) + "沒有可以施展的絕招。\n");

    return ob->perform_action(me, act, target);
}

int help (object me)
{
    write(@HELP
指令格式﹕perform <技能:絕招> [on <施招對象>]

在戰鬥中使用所學技能的絕招來和施招對象對戰，絕招可以參考
個別的技能所提供的HELP。

例如： perform sword:snowblade on guard

就是指定所 enable 的劍法的 snowblade 這招來對 guard 施展。

在你使用某一個技能的絕招之前﹐你必須先用 enable 指令來指定你要使用的技能。

也可以直接寫武功名稱﹐例如 perform butterfly-steps:disappear﹐
這門武功要先 enable 在某個技能種類上。

劍、刀、槍等兵器類的絕招要手持對應的兵器﹔徒手、閃躲、招架、
內功等不需要兵器。
 
HELP
    );
    return 1;
}
