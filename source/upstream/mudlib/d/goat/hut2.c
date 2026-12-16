// /d/goat/hut2.c — 野羊山：木屋。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;


void init()
{
    ::init();
    add_action("do_enter", "enter");
}

// enter 小洞：鑽進木屋後頭的隔間（使用者定案，2026-12-16）；隔間 out 回來。
int do_enter(string arg)
{
    object me = this_player();

    if( arg && arg != "" && arg != "小洞" && arg != "洞" && arg != "hole" ) return 0;
    message_vision("$N彎下腰﹐從牆根下的小洞鑽了進去。\n", me);
    me->move(__DIR__"closet");
    message("vision", me->name() + "從牆根下的小洞鑽了進來。\n", environment(me), me);
    return 1;
}

void create()
{
    set("short", "木屋");
    set("long", @LONG
木屋是寨裏嘍囉們睡覺的地方﹐一排通鋪上被褥亂成一團﹐汗臭、酒氣與腳臭混在一塊﹐熏得人頭昏腦脹。西面的木板牆下破了一個小洞﹐勉強容得一人彎腰鑽過﹐洞口的地面被磨得光溜溜的。
LONG
    );
    set("exits", ([
        "north" : __DIR__"square",
        "east" : __DIR__"path2",
    ]));
    set("objects", ([
        __DIR__"npc/fierce_bandit" : 2,
    ]));
    set("detail/小洞", "木板牆根下破了一個小洞﹐邊緣的木板早被磨得光滑﹐洞後隱約透出一股霉味﹐看來可以鑽進去 (enter) 看看。\n");
    set("detail/洞", "木板牆根下破了一個小洞﹐邊緣的木板早被磨得光滑﹐洞後隱約透出一股霉味﹐看來可以鑽進去 (enter) 看看。\n");
    set("map/area", "野羊山");
    setup();
}
