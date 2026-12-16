// /d/goat/gate.c — 野羊山：野羊山山寨。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

#include <ansi.h>

// 寨門機關（使用者定案，2026-12-16，docs/AREA_GOAT.md）：
// 從外面進來 1 tick 後牆頭有人喊話；show 羊角刀或野羊山腰牌就開門，3 tick 後關門；
// show 其他東西就挨一記冷箭（扣氣 50，最多扣到氣上限的一半）。從寨裡往南出來不必出示。
#define OPEN_TICKS  3
#define ARROW_DMG   50
#define LEAVING     "goat/leaving_gate"   // 玩家暫存：剛從寨裡出來

void init()
{
    object me = this_player();

    ::init();
    add_action("do_show", "show");
    if( !userp(me) ) return;
    if( me->query_temp(LEAVING) ) {
        me->delete_temp(LEAVING);
        return;
    }
    call_out("shout", 2, me);
}

void shout(object me)
{
    if( !objectp(me) || environment(me) != this_object() ) return;
    tell_object(me, "寨牆上有人扯著嗓子罵道﹕「想進寨就把憑證亮 (show) 出來﹐不然趁早給老子滾﹗」\n");
}

int is_pass(object ob)
{
    return base_name(ob) == "/d/npc/obj/horn_blade" || ob->query("goat_tally");
}

int do_show(string arg)
{
    object me = this_player(), ob;
    int dmg, cap;

    if( !arg || arg == "" ) return notify_fail("你要亮出什麼東西﹖\n");
    if( !objectp(ob = present(arg, me)) ) return notify_fail("你身上沒有這樣東西。\n");

    message_vision("$N舉起手上的" + ob->name() + "朝著山寨揮了揮。\n", me);
    if( is_pass(ob) ) {
        if( !query_temp("gate_open") )
            message_vision(HIW "牆頭上的人罵罵咧咧地拉開門閂﹐寨門「嘎吱」一聲開了。\n" NOR, me);
        set_temp("gate_open", 1);
        remove_call_out("close_gate");
        call_out("close_gate", OPEN_TICKS * 2);
        return 1;
    }

    message_vision(HIR "牆頭上罵了一聲「滾你奶奶的﹗」﹐一支冷箭颼地朝$N射了過來﹗\n" NOR, me);
    dmg = ARROW_DMG;
    cap = me->query_stat_maximum("kee") / 2;
    if( dmg > cap ) dmg = cap;
    if( dmg > 0 ) me->consume_stat("kee", dmg);
    return 1;
}

void close_gate()
{
    object inside;

    delete_temp("gate_open");
    tell_room(this_object(), HIW "寨門「砰」地一聲又關上了。\n" NOR);
    if( objectp(inside = find_object(__DIR__"path1")) )
        tell_room(inside, HIW "寨門「砰」地一聲又關上了。\n" NOR);
}

int valid_leave(object me, string dir)
{
    if( dir == "north" && !query_temp("gate_open") )
        return notify_fail("寨門緊緊關著﹐推也推不動。\n");
    return ::valid_leave(me, dir);
}

void create()
{
    set("short", "野羊山山寨");
    set("long", @LONG
一道粗木紮成的寨牆攔住了山路﹐寨門緊緊閉著﹐門上釘滿了生鏽的鐵釘。牆頭上不時探出幾個腦袋﹐手裏的弓箭有意無意地對著山路﹐牆根下插著幾支斷箭﹐箭桿上的血跡早已發黑。
LONG
    );
    set("outdoors", "goat");
    set("exits", ([
        "north" : __DIR__"path1",
        "south" : __DIR__"sroad2",
    ]));
    set("map/area", "野羊山");
    setup();
}
