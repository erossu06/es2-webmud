// /d/blackwind/foothill.c — 黑風山寨（黑風山）：山腳下。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>
#include <command.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_enter", "enter");
}

// enter 當成一般出口；系統的 enter 指令會先攔下，所以這裡轉給 go。
int do_enter(string arg)
{
    if( arg && arg != "" ) return 0;
    return GO_CMD->main(this_player(), "enter");
}

void create()
{
    set("short", "山腳下");
    set("long", @LONG
一座小山就在你的面前，四周還生了一叢叢的芒草，到了這裡，與先前所看到的黃沙小路荒涼的景色有著大大的不同，路旁有一間小茶棚，你可以到那邊去喝口水探聽一下消息，你還看到在芒草中有個傾倒的路碑。
LONG
    );
    set("exits", ([
        "south" : __DIR__"country_road",
        "north" : __DIR__"forest_path",
        "enter" : __DIR__"tea_shed",
    ]));
    set("objects", ([
        __DIR__"npc/waiter" : 1,
    ]));
    set("detail/路碑", "路碑斜斜地倒在芒草叢裡，碑身半埋進土中，風吹雨打得坑坑窪窪，依稀還認得出「黑風」兩個字，底下的字已經磨得看不清了。\n");
    set("map/area", "黑風山");
    setup();
}
