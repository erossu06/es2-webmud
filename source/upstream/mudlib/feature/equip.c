/*
 *  Package: Equip
 *  Summary: An entity that can be equipped, such as weapon, armor, etc.
 */
#include <ansi.h>
#include <combat.h>
#include <dbase.h>
#include <name.h>
#include <move.h>
#include <type.h>

private void
apply(mapping a)
{
    string prop;
    mixed app;
    mapping applied;

    applied = environment()->query_temp("apply");
    if( !mapp(applied) ) applied = ([]);

    foreach(prop, app in a) {
        switch(typeof(app)) {
        case INT:
        case FLOAT:
            applied[prop] += app;
            break;
        case ARRAY:
        case MAPPING:
        case OBJECT:
        case STRING:
            if( undefinedp(applied[prop]) ) applied[prop] = ({ app });
            else if( arrayp(applied[prop]) ) applied[prop] += ({ app });
            else error("Incompatible equipment apply.\n");
            break;
        default:
            error("Illegal type of equipment apply.\n");
            break;
        }
    }
}

private void
unapply(mapping a)
{
    string prop;
    mixed app;
    mapping applied;

    applied = environment()->query_temp("apply");
    if( !mapp(applied) ) applied = ([]);

    foreach(prop, app in a) {
        switch(typeof(app)) {
        case INT:
        case FLOAT:
            applied[prop] -= app;
            break;
        case ARRAY:
        case MAPPING:
        case OBJECT:
        case STRING:
            if( !arrayp(applied[prop]) )
                error("Unconsistent type of apply encountered when attempt to unapply.\n");
            applied[prop] -= ({ app });
            break;
        default:
            error("Illegal type of equipment apply.\n");
            break;
        }
    }
}

int
unequip()
{
    object owner;
    mapping prop, applied_prop;
    string *apply, equipped, type;

    if( !(owner = environment())->is_character() ) return 0;

    if( !stringp(equipped = query("equipped")) )
        return notify_fail("你目前並沒有裝備這樣東西。\n");

    // This is a speed-generality concern hack.
    // Assume we wield this as 'sword', so we mark the wield in ourself
    // with set("equipped", "weapon/sword"), and call player->set_temp(
    // "weapon/sword", this_object(). Here the "weapon/sword" is the
    // equipped path in the database.
    owner->delete_temp(equipped);
    delete("equipped");

    if( mapp(prop = query("apply_" + equipped)) )
        unapply(prop);

    return 1;
}

varargs int
wear(string on_part)
{
    object owner, old;
    mapping armor_prop;
    string *apply;
    mixed valid_types;

    // Only character object can wear armors.
    if( !(owner = environment())->is_character() ) return 0;

    // If already equipped in another usage, unequip first.
    if( query("equipped") && !unequip() ) return 0;

    // Check if this can be worn on some owner's body part.
    valid_types = query("wear_as");
    if( on_part ) {
        if( stringp(valid_types) ) {
            if(on_part != valid_types)
                return notify_fail("這樣東西不能被當作這類護具使用。\n");
        } else if( arrayp(valid_types) ) {
            if(member_array(on_part, valid_types)==-1)
                return notify_fail("這樣東西不能被當作這類護具使用。\n");
        } else 
            return notify_fail("這樣東西不能當作護具。\n");
    } else {
        if( stringp(valid_types) ) on_part = valid_types;
        else if( arrayp(valid_types) ) on_part = valid_types[0];
        else return notify_fail("這樣東西不能當作護具。\n");
    }

    // Ask race/class daemon to check if we can wield such weapon.
    notify_fail("你的種族或職業不允許你使用這種護具。\n");
    if( !(RACE_D(owner->query_race())->valid_wear(owner, this_object(), on_part))
    ||    !(CLASS_D(owner->query_class())->valid_wear(owner, this_object()), on_part))
        return 0;

    // if any object occupying on the same part, unequip it.
    if( old = owner->query_temp("armor/" + on_part) ) 
        if( !old->unequip() ) return 0;

    // Apply armor properties if any.
    if( mapp(armor_prop = query("apply_armor/" + on_part)) )
        apply(armor_prop);

    // okay, wear it.
    owner->set_temp("armor/" + on_part, this_object());
    set("equipped", "armor/" + on_part);

    return 1;
}

// 握法的排列順序（使用者指示，2026-12-15）：所有武器一律「單握 -> 左握 -> 雙握」。
// 不管武器檔裡 wield_as 怎麼排，顯示與預設裝備都照這個順序；同一類裡維持原本的先後。
string *
query_wield_types()
{
    mixed w = query("wield_as");
    string *types, *one = ({}), *second = ({}), *two = ({});
    string t;

    if( stringp(w) ) return ({ w });
    if( !arrayp(w) ) return ({});
    types = filter_array(w, (: stringp($1) :));
    foreach(t in types) {
        if( t[0..9]=="secondhand" ) second += ({ t });
        else if( t[0..8]=="twohanded" ) two += ({ t });
        else one += ({ t });
    }
    return one + second + two;
}

private int wield_as_skill(string as_skill);

varargs int
wield(string as_skill)
{
    object owner;
    string *types;
    mixed why;
    int i;

    // Only character object can wear armors.
    if( !objectp(owner = environment())
    ||	!owner->is_character() ) return 0;

    if( !sizeof(types = query_wield_types()) )
        return notify_fail("這樣東西不能當作武器。\n");

    if( as_skill ) {
        if( member_array(as_skill, types)==-1 )
            return notify_fail("這樣東西不能被當作這類武器使用。\n");
        return wield_as_skill(as_skill);
    }

    // 沒有指定握法：照「單握 -> 左握 -> 雙握」依序試，前一種裝不上（太重、手沒空…）
    // 才換下一種（使用者指示，2026-12-15）。全部都不行時，顯示第一種（單握）不行的原因。
    if( wield_as_skill(types[0]) ) return 1;
    why = query_notify_fail();
    for(i=1; i<sizeof(types); i++)
        if( wield_as_skill(types[i]) ) return 1;
    if( why ) notify_fail(why);
    return 0;
}

private int
wield_as_skill(string as_skill)
{
    object owner, old;
    mapping weapon_prop;

    owner = environment();

    // If already equipped in another usage, unequip first.
    if( query("equipped") && !unequip() ) return 0;

    // if any object occupying on the same part, unequip it.
    if( old = owner->query_temp("weapon/" + as_skill) ) 
        if( !old->unequip() ) return notify_fail("你無法取下正在使用中的同種類武器");

    // Ask race/class daemon to check if we can wield such weapon.
    notify_fail("你的種族或職業不允許你使用這種武器。\n");
    if( !(RACE_D(owner->query_race())->valid_wield(owner, this_object(), as_skill))
    ||    !(CLASS_D(owner->query_class())->valid_wield(owner, this_object()), as_skill))
        return 0;

    // Apply the weapon properties if any.
    if( mapp(weapon_prop = query("apply_weapon/" + as_skill)) )
        apply(weapon_prop);

    // Set information about wielded.
    owner->set_temp("weapon/" + as_skill, this_object());
    set("equipped", "weapon/" + as_skill);

    return 1;
}

void
attack_with(object me, object opponent, string skill_type)
{
    SKILL_D(skill_type)->attack_using(me, opponent, this_object());
}



int
inflict_damage(int strength, object victim)
{
    class damage_parameter dam;
    object owner;
    string skill;
    int damage, weight, max_bonus, bonus = 0, exp;


    owner = environment();
    if( ! owner ) return 0;


    if( stringp(skill = query("equipped")) ) {
        if( skill[0..6] != "weapon/" ) return 0;
        skill = skill[7..];
    }
    else return 0;

    if( userp(owner) ) {

        if( weight() > strength ) return 0;
    }


    if( !classp(dam = query("damage/" + skill)) ) return 0;

    max_bonus = dam->multipler * dam->range * dam->bonus / 100;


    bonus = random(strength / 20000) + weight / 1000;
    if( bonus > max_bonus ) bonus = max_bonus;


    // Trigger chance is a flat function of skill alone (10% at 0, +1% per 5
    // skill, capping at 50% at the skill ceiling of 200) -- deliberately
    // decoupled from `bonus`/`max_bonus` so neither weapon choice nor a
    // player's own strength/kee (and anything that might boost them, e.g.
    // berserk) can push the trigger rate past this ceiling.
    if( owner->query_learn("powerblow")
    &&	random(100) < 10 + owner->query_skill("powerblow")/5 )
    {
        bonus = max_bonus;
        damage = dam->multipler * dam->range;
        // 重擊術經驗（使用者定案，2026-10-12）：
        // random(1+加成上限) × (1 + 重擊術等級/20) × 膂力/5，
        // 每把武器各自判定，雙持時兩手都可獲得；另乘人物等級加成。
        // 武器是一般物品，沒有權限呼叫玩家受保護的 improve_skill()（會出錯並讓
        // 玩家心跳停掉、不再出招），改用不受保護、算法相同的 improve_skill_exact()；
        // 原本 improve_skill() 點數為 0 時算 1，這裡照舊（2026-12-05）。
        exp = random(1 + max_bonus)
            * (1 + owner->query_skill("powerblow", 1) / 20)
            * owner->query_attr("str") / 5;
        owner->improve_skill_exact("powerblow", exp > 0 ? exp : 1);
    }
    else damage = dam->multipler * (1+random(dam->range));

    damage += dam->roll;
    damage += bonus;
    damage += environment()->query_temp("apply/damage");

    // 新版武功的傷害百分比（見 COMBAT_D->fight()），在扣防具之前套用。
    if( owner->query_temp("martial_damage_pct") > 0 )
        damage = damage * owner->query_temp("martial_damage_pct") / 100;

    if( !owner->query_temp("martial_no_armor") )
        damage -= random(victim->resist_damage(damage, this_object()));

    if( damage > 0 ) 
        return (int)victim->receive_damage(damage, this_object(), owner);

    return 0;
}

void
init_damage(int x, int y, int z, int r, mixed *slist ...)
{
    string skill;
    class damage_parameter dp;
    
    dp = new(class damage_parameter);
    dp->multipler = x;
    dp->range = y;
    dp->bonus = z;
    dp->roll = r;

    foreach(skill in slist)
        set("damage/" + skill, dp);

    set("phase", PHASE_PHYSICAL);
}

