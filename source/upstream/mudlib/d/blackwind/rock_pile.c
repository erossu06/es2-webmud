// /d/blackwind/rock_pile.c — 黑風山寨（黑森林）：亂石堆。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_climb", "climb");
}

int do_climb(string arg)
{
    object me = this_player();

    if( arg && arg != "石堆" && arg != "亂石" && arg != "rocks" ) return 0;
    message_vision("$N手腳並用﹐踩著石縫攀上亂石堆﹐翻了過去。\n", me);
    me->move(__DIR__"valley");
    message("vision", me->name() + "從亂石堆上翻了過來。\n", environment(me), me);
    return 1;
}

void create()
{
    set("short", "亂石堆");
    set("long", @LONG
一道山壁橫在眼前﹐壁下堆著一大片亂石﹐大的有如磨盤﹐石縫間長滿了雜草﹐看樣子是從山上崩落下來的。亂石堆得比人還高﹐恰好把山壁間的一處缺口堵得嚴嚴實實﹐缺口後頭隱約露出幾截焦黑的屋簷。
LONG
    );
    set("exits", ([
        "southeast" : __DIR__"forest_e3",
    ]));
    set("detail/石堆", "這堆亂石雖然高﹐石塊之間卻有不少可以落腳的地方﹐小心一點應該能翻 (climb) 過去。\n");
    set("detail/亂石", "這堆亂石雖然高﹐石塊之間卻有不少可以落腳的地方﹐小心一點應該能翻 (climb) 過去。\n");
    set("map/area", "黑森林");
    setup();
}
