// /d/chin/n30.c — 內書房（N30）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_roll", "roll");
}

/* roll 筆筒：留下記號，個人讓雜物倉（F16）往北通往傳武廳的暗道顯現；走進傳武廳或離線前一直有效，重複下指令不會讓暗道消失。 */
int do_roll(string arg)
{
    object me = this_player();

    if( arg != "筆筒" ) return notify_fail("你要轉什麼？\n");
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    me->set_temp("chin/pen_rolled", 1);
    tell_object(me, "你兩手用力將銅筆筒轉了一圈，突然隱約聽到似乎在北邊方向傳來「轟通！轟通！」的聲音。\n");
    message("vision", me->name() + "兩手用力將桌上的銅筆筒轉了一圈。\n", this_object(), ({ me }));
    return 1;
}


void create()
{
    set("short", "內書房");
    set("long", @LONG
這裡是哭笑門門主劉乙忘玄的內書房。一張桃木桌，一把鑲金虎頭椅，地上鋪著色彩斑斕的五堂鎮陳家地毯，壁上掛著幾幅前天朝名匠宋娠娠的字帖和國畫……往上看，可以由壁頂透明的斜窗望見外邊的天色。
LONG
    );
    set("detail/桃木桌", "一張用上等桃木手工巧製成的書桌，上面放著一個銅製的筆筒。");
    set("detail/筆筒", "這個筆筒經你仔細察勘後竟然發現它似乎可以轉動 (roll)。");
    set("exits", ([
        "east" : __DIR__"p30",
    ]));
    set("map/area", "青邪宮");
    setup();
}
