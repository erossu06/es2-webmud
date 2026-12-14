// /d/chin/f14.c — 哭笑門傳武廳（F14）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

/* 從雜物倉（F16）的暗道走進傳武廳，內書房（N30）轉筆筒留下的記號就用掉了；想再走暗道要回去重轉。 */
void init()
{
    ::init();
    this_player()->delete_temp("chin/pen_rolled");
}


void create()
{
    set("short", "哭笑門傳武廳");
    set("long", @LONG
這裡是哭笑門最具有神祕色彩的傳武內室，廳中除了一些擺設兵器的架子外，最顯目的就是掛在大廳中央那幅大大的「武」字，這裡的空氣瀰漫著一股奇怪的霉味，似乎很久沒人來過了，你見到這座空堂的角落有個奇怪的銅人像，身上密密麻麻地好像畫了些什麼……大堂的另一角是一張透著寒氣的圓型石床，東邊似乎有個空曠的庭院。
LONG
    );
    set("exits", ([
        "east" : __DIR__"h14",
        "north" : __DIR__"f12",
        "south" : __DIR__"f16",
    ]));
    set("objects", ([
        __DIR__"npc/chen_wei" : 1,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
}
