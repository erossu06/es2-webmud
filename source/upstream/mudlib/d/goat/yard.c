// /d/goat/yard.c — 野羊山：練武場。敘述：舊站敘述。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "練武場");
    set("long", @LONG
你走進這個練武場時，不小心被一件物事絆了一下，定神一看赫然是一具剛死不久的屍體！練武場頗大，你的東邊堆了一堆柴草正在焚燒不知什麼東西，傳來一陣惡臭。地上到處拋著折斷的兵器，盾牌，以及死狀悽慘的屍體，四周靜悄悄地竟是半點人聲也沒有。
LONG
    );
    set("outdoors", "goat");
    set("exits", ([
        "south" : __DIR__"cliff_top",
    ]));
    set("objects", ([
        __DIR__"npc/li_fong_hwa" : 1,
    ]));
    set("map/area", "野羊山");
    set("map/layer", "峭壁上");
    setup();
    replace_program(ROOM);
}
