// /d/blackwind/wind_road2.c — 黑風山寨（黑風寨）：黑風道。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_move", ({ "move", "push" }));
}

int do_move(string arg)
{
    object room;

    if( arg != "紅石獅子" && arg != "紅色石獅子" && arg != "石獅子" && arg != "lion" ) return 0;
    message_vision("$N使勁勉強地將紅色石獅子移動一點點﹐突然一聲轟隆巨響。\n", this_player());
    room = load_object(__DIR__"banyan2");
    if( objectp(room) && !room->query("exits/northeast") ) {
        room->set("exits/northeast", __DIR__"side_yard");
        tell_room(room, "東北邊的老榕樹後忽然傳來一陣轟隆聲響﹐一道暗門緩緩移了開來。\n");
    }
    return 1;
}

void create()
{
    set("short", "黑風道");
    set("long", @LONG
由於十幾年前這裡曾經是戰地堡壘，為了便於指揮，許多五顏六色的舊軍旗都插在兩旁，雖然戰事已過，但是這些軍旗還是沒被移動，隱約還可以看出上面繡著龍，往前方左右一看，還分別立著兩尊石獅子。
LONG
    );
    set("exits", ([
        "south" : __DIR__"wind_road1",
        "north" : __DIR__"banyan1",
    ]));
    set("detail/石獅子", "兩尊石獅子分立在道路左右，一尊漆成紅色，一尊漆成黑色，紅的那尊底座四周的泥土有被拖動過的痕跡，看來可以移動 (move) 它。\n");
    set("map/area", "黑風寨");
    setup();
}
