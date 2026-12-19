// /d/qiaoyin_east/fork.c — 喬陰東郊（J12）。依使用者設計表（2026-11-16）。
// 2026-12-13 使用者指示：這格就是舊站的林間道，房名、敘述改用舊站；northeast 接黑風山寨的小徑（d/blackwind/）。
// 2026-12-19 使用者指示：east 接往武威營擂台的林間小路（d/arena/，見 docs/AREA_ARENA.md）。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_pass", "pass");
}

int do_pass(string arg)
{
    if( arg != "草叢" && arg != "grass" ) return 0;
    message_vision("$N彎下身撥開草叢，一低頭鑽了進去。\n", this_player());
    this_player()->move(__DIR__"thicket");
    message("vision", this_player()->name() + "從草叢外鑽了進來。\n",
        environment(this_player()), this_player());
    return 1;
}

void create()
{
    set("short", "林間道");
    set("long", @LONG
這條道路南邊隱隱傳來水聲，似乎有個水源，但是南邊長滿高大的樹木和密集的草叢，要走過去可能不容易，東北邊林間可以看到有條小徑通入北邊森林。
LONG
    );
    set("exits", ([
        "westup" : __DIR__"mountain_road",
        "south" : __DIR__"hut",
        "northeast" : "/d/blackwind/trail",
        "east" : "/d/arena/path",
    ]));
    set("objects", ([
        __DIR__"npc/traveler" : 2,
    ]));
    set("detail/草叢", "草叢又高又密，底下卻有被人踩出來的痕跡，應該可以穿 (pass) 過去。\n");
    set("map/area", "喬陰東郊");
    setup();
}
