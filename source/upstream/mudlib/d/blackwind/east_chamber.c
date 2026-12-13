// /d/blackwind/east_chamber.c — 黑風山寨（黑風寨）：廂房。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>
#include <ansi.h>

inherit ROOM;

void init()
{
    ::init();
    if( userp(this_player()) && !query("lee_out") ) call_out("lee_appears", 0, this_player());
}

void lee_appears(object me)
{
    object lee;

    if( query("lee_out") || !objectp(me) || environment(me) != this_object() ) return;
    set("lee_out", 1);
    message_vision("突然間一個黑影躍了出來﹐$N嚇得連退了好幾步...\n", me);
    lee = new(__DIR__"npc/lee_hon_yun");
    lee->move(this_object());
    message_vision("$N惡狠狠地瞪了$n一眼﹐喝道﹕「混帳﹐去死吧﹗」\n", lee, me);
    lee->kill_ob(me);
}

// 房間重置時李洪雲才會再躲回床簾後。
void reset()
{
    ::reset();
    if( !present("lee hon-yun", this_object()) ) delete("lee_out");
}

void create()
{
    set("short", "廂房");
    set("long", @LONG
這裡是一間佈置得相當精緻的雅房，到處都是金器銀器，牆邊小茶几上更擺著看起來相當名貴的茶具，眼前的床簾是放下來的，床邊的牆上掛著一把寶劍。
LONG
    );
    set("exits", ([
        "west" : __DIR__"east_corridor",
    ]));
    set("detail/床簾", "厚重的錦緞床簾垂到地面﹐把床裏遮得嚴嚴實實﹐看不見裏頭有什麼。\n");
    set("detail/寶劍", "牆上掛著一把連鞘的寶劍﹐劍鞘鑲金嵌玉﹐看來只是擺著充場面的。\n");
    set("map/area", "黑風寨");
    setup();
}
