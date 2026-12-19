// /d/chin/r14.c — 爛泥塘（R14）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_whistle", "whistle");
}

/* whistle：吹口哨叫泥塘裡的踏天神牛（女兒村匕法解謎，使用者定案，2026-12-20）：
   - 每一輪重生（房間重置）只叫得出一頭；這一輪的已經被殺，或還在泥塘邊，吹了不會再出來。
   - 平時只有午時前後一個時辰（巳、午、未，遊戲時間 9:00～14:59）叫得出來；
     身上帶著尋找小金鼠標記（聽語小梅說過小雪雪）的人不論何時都叫得出來。
   - 叫不出來時只有老牛懶洋洋的反應，不說原因。 */
#define OX          "/d/chin/npc/old_ox"
#define Q_ASKED     "daughter_dagger/asked"

#include <localtime.h>

object ox;          // 這一輪叫出來的踏天神牛
int ox_spawned;     // 這一輪已經叫出過

private int ox_hour()
{
    int hour = NATURE_D->game_time(1)[LT_HOUR];
    return hour >= 9 && hour < 15;
}

int do_whistle(string arg)
{
    object me = this_player();

    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    tell_object(me, "你撮起嘴唇吹了一聲響亮的口哨。\n");
    message("vision", me->name() + "撮起嘴唇吹了一聲響亮的口哨。\n", this_object(), ({ me }));
    if( objectp(ox) && environment(ox) == this_object() ) return 1;   // 這一輪的還在泥塘邊
    if( ox_spawned || (!me->query_temp(Q_ASKED) && !ox_hour()) ) {
        tell_room(this_object(), "泥塘裡的老牛懶洋洋地抬了抬眼皮，哞了一聲，又把頭埋回泥裡去了。\n");
        return 1;
    }
    ox = new(OX);
    ox->move(this_object());
    ox_spawned = 1;
    tell_room(this_object(), "泥塘裡的老牛甩了甩尾巴，慢吞吞地爬了上來。\n");
    return 1;
}

/* 房間重置就是新的一輪：上一頭已經死了，下一個人才叫得出新的。
   上一頭還活著就留著，這一輪仍算牠。 */
void reset()
{
    ::reset();
    if( !objectp(ox) ) ox_spawned = 0;
}


void create()
{
    set("short", "爛泥塘");
    set("long", @LONG
後院在這裡塌陷成一片低窪，終年積著濕泥，踩上去咕嘰作響，泥面上冒著零星的氣泡，帶出一股悶悶的腥氣。塘邊的草被啃得短短的，泥地裏深深淺淺印著一排排蹄印，看來常有大牲口來此打滾。
LONG
    );
    set("detail/爛泥塘", "大大的爛泥塘裡有隻老牛在，你可以試叫 (whistle) 牠看看。");
    set("exits", ([
        "west" : __DIR__"p14",
        "east" : __DIR__"t14",
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
}
