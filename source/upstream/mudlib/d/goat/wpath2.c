// /d/goat/wpath2.c — 野羊山：小路。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小路");
    set("long", @LONG
小路越走越窄﹐兩旁的山壁漸漸逼近﹐抬頭只見一線天光。石縫裏長著幾叢枯黃的野草﹐山風穿過峽口﹐帶起嗚嗚的聲響﹐路邊一塊大石上插著一柄斷刀﹐刀柄纏的布條早已褪了顏色。
LONG
    );
    set("outdoors", "goat");
    set("exits", ([
        "north" : __DIR__"cliff",
        "southeast" : __DIR__"wpath1",
    ]));
    set("map/area", "野羊山");
    setup();
    replace_program(ROOM);
}
