// /d/qiaoyin/pawnshop.c — 喬陰縣（J6）。依使用者設計表（2026-10-16）。
// 2026-12-13 使用者指示：敘述改回舊站原文（五堂陸家的分店），「當舖」「舖子」統一寫成「當鋪」「鋪子」。

#include <room.h>

inherit HOCKSHOP;

void create()
{
    set("short", "和豐當鋪");
    set("long", @LONG
這是一家規模不大的當鋪，雖然佈置得相當得體但是似乎冷冷清清的沒有甚麼人。這家和豐當鋪是五堂鎮陸姓一堂所開的和豐當鋪的分店，只是最近幾年才在這裡開業的，有謠言說這家鋪子只是個幌子，實際上是用來做一些其他的黑白兩道上的大買賣。
LONG
    );
    set("exits", ([
        "west" : __DIR__"mid_lane1",
    ]));
    set("objects", ([
        __DIR__"npc/hsiao_bi_chen" : 1,
        "/d/qiaoyin/npc/hsiao_lang_sheng" : 1,
    ]));
    set("map/area", "喬陰縣");
    setup();
}
