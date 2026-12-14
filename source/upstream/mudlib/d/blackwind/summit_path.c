// /d/blackwind/summit_path.c — 黑風山寨（黑風山）：山頂小徑。敘述：舊站敘述。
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
    set("short", "山頂小徑");
    set("long", @LONG
這裡是樹叢中一條小徑，黑風無法吹進來這裡，往前一望豎立著一個相當老舊的大鐵門，兩旁立著兩尊石麒麟，石樑上還掛著一個大大的牌匾，想不到在這種荒郊野外竟會有如此的建築。
LONG
    );
    set("exits", ([
        "south" : __DIR__"summit",
        "enter" : __DIR__"wind_road1",
    ]));
    set("detail/牌匾", "牌匾的漆早已斑駁，上頭三個大字「黑風寨」卻是用鐵水澆鑄進木頭裡的，筆畫粗獷，隔著老遠都看得清清楚楚。\n");
    set("detail/石麒麟", "兩尊石麒麟昂首踞在鐵門左右，身上的鱗甲被風沙磨得圓鈍，一隻的前爪還缺了一角，模樣仍舊威猛。\n");
    set("map/area", "黑風山");
    create_door("enter", "寨門", "out", 0);   // 季佩會把寨門關上（見 npc/chi_pai.c）
    setup();
}
