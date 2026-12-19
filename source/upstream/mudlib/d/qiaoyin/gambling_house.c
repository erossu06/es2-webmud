// /d/qiaoyin/gambling_house.c — 喬陰縣（J8）：金錢賭坊（十八仔，設計見 docs/GAMBLE_EIGHTEEN.md）。
//
// 使用者決定（2026-12-19）：位置在北大街（north_street3）西邊，但測試沒問題前先不開路，
// 北大街不加 west；巫師用 goto 進來，east 單向回北大街。非戰區、不可偷竊。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "金錢賭坊");
    set("long", @LONG
賭坊門口垂著一面褪色的藍布簾子，一掀開便是撲鼻而來的汗味與劣酒氣。屋裡只擺著一張長長的賭桌，桌面被摸得油亮，正中擱著一只粗瓷大碗，骰子落進碗裡叮噹亂響。賭客圍得裡三層外三層，吆喝聲、嘆氣聲此起彼落，人人兩眼都盯著碗底。
LONG
    );
    set("detail", ([
        "賭桌" : "一張長長的賭桌，桌面被摸得油亮，正中擱著一只粗瓷大碗。桌邊用硃筆寫著規矩：莊家與每位客官各擲四顆骰子，兩顆成對，另兩顆的點數相加比大小，同點算莊家贏。想試試手氣，可以下注 (bet)。\n",
    ]));
    set("exits", ([
        "east" : __DIR__"north_street3",
    ]));
    set("objects", ([
        __DIR__"npc/gamer" : 1,
    ]));
    set("no_fight", 1);
    set("no_steal", 1);
    set("map/area", "喬陰縣");
    setup();
    replace_program(ROOM);
}
