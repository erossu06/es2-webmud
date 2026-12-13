// /d/blackwind/banyan2.c — 黑風山寨（黑風寨）：老榕道。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>
#include <command.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_enter", "enter");
}

int do_enter(string arg)
{
    if( arg != "大廳" && arg != "hall" ) return 0;
    message_vision("$N推開廳門﹐走了進去。\n", this_player());
    this_player()->move(__DIR__"great_hall");
    message("vision", this_player()->name() + "推開廳門走了進來。\n", environment(this_player()), this_player());
    return 1;
}

// 往東北（偏院）的暗門要在黑風道移動紅石獅子才會打開；房間重置時再關上。
void reset()
{
    ::reset();
    delete("exits/northeast");
}

void create()
{
    set("short", "老榕道");
    set("long", @LONG
周圍的老榕樹間夾雜著一些黃色、白色不知名的小野花，飄來陣陣的花香，涼風微微吹來，而且路面上鋪滿細細白色的小石子，走起來沙沙地響，路旁老榕參天，而北邊看起來好像是一間香堂，東邊是一間相當大的大廳。
LONG
    );
    set("exits", ([
        "south" : __DIR__"banyan1",
    ]));
    set("objects", ([
        __DIR__"npc/bandit_rough" : 1,
        __DIR__"npc/bandit_guard" : 2,
    ]));
    set("detail/大廳", "東邊的大廳氣派不凡，兩扇朱漆廳門厚重結實，門環擦得發亮，伸手一推 (enter) 便能進去。\n");
    set("map/area", "黑風寨");
    setup();
}
