// concentrate.c：凝神戒備。NEW
// 設計：docs/CONCENTRATE.md（使用者定案，2026-12-17）
//   警覺性提升為 150%：以使用當下的警覺性（屬性、精、裝備與身上其他加成都算進去）
//   加上一半，不設上限。消耗神 20，持續 30 個心跳；效果還在時不能再用。

#include <ansi.h>

inherit F_CLEAN_UP;

#define CND           "concentrate"
#define SEN_COST      20
#define TICKS         30
#define TICK_SECONDS  2

void create() { seteuid(getuid()); }

int main(object me, string arg)
{
    int bonus;

    if( me->is_busy() )
        return notify_fail("你正忙著，靜不下心來。\n");

    if( mapp(me->query_condition(CND)) )
        return notify_fail("你已經凝神戒備著四周的動靜了。\n");

    if( me->query_stat("sen") < SEN_COST )
        return notify_fail("你的心神太過疲憊，無法凝聚精神。\n");

    bonus = me->query_ability("awarness") / 2;
    if( bonus < 1 ) bonus = 1;

    me->consume_stat("sen", SEN_COST);
    message_vision(HIC "$N深吸一口氣，屏息凝神，耳目留意著四周每一絲細微的動靜。\n" NOR, me);
    me->set_condition(CND, ([
        "apply":  ([ "awarness": bonus ]),
        "until":  time() + TICKS * TICK_SECONDS,
        "serial": time() * 1000 + random(1000),
    ]));
    me->start_busy(1);
    return 1;
}

int help(object me)
{
    write(@HELP
指令格式﹕concentrate

凝神戒備。屏息凝神留意四周的動靜，一段時間內警覺性提升為原本的一倍半，
更容易察覺躲在暗處的人，也比較不容易被人從背後偷襲。

　 ●加成：以使用當下的警覺性計算，身上裝備與其他效果的加成都算在內。
　 ●代價：消耗神 20，使用後停頓 1 回合。
　 ●持續：約一分鐘；效果還在時無法再次使用。

躲藏的人仍有機會不被發現：潛行功夫越深，藏得越好。
HELP
    );
    return 1;
}
