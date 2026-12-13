// /d/blackwind/west_chamber.c — 黑風山寨（黑風寨）：廂房。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_roll", ({ "roll", "turn" }));
}

int do_roll(string arg)
{
    object box;

    if( arg != "枝幹" && arg != "盆栽" && arg != "branch" ) return 0;
    if( query("box_out") ) {
        write("你轉了轉枝幹﹐什麼事也沒有發生。\n");
        return 1;
    }
    set("box_out", 1);
    message_vision("$N轉動盆栽的枝幹﹐突然間轟隆一聲﹐一個寶盒從牆邊移了出來﹗\n", this_player());
    box = new(__DIR__"obj/gold_box");
    box->move(this_object());
    return 1;
}

void reset()
{
    object box;

    ::reset();
    if( objectp(box = present("gold box", this_object())) ) destruct(box);
    delete("box_out");
}

void create()
{
    set("short", "廂房");
    set("long", @LONG
這裡是走道西側的廂房，佈置得非常雅素，到處雪白色一片，令人感到相當舒服，心曠神怡，還佈置著一些盆栽，剪裁得相當美觀。
LONG
    );
    set("exits", ([
        "east" : __DIR__"east_corridor",
    ]));
    set("detail/盆栽", "種植著一些小榕樹, 其中有一盆顯得特別奇異, 只剩枝幹而沒有葉子, 且枝幹顯得相當光滑, 似乎可以轉動 (roll) 它。\n");
    set("detail/枝幹", "這盆只剩枝幹的小榕樹﹐枝幹被摸得油光發亮﹐似乎可以轉動 (roll) 它。\n");
    set("map/area", "黑風寨");
    setup();
}
