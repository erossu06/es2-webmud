// /d/qiaoyin/east_street2.c — 喬陰縣（P10）。依使用者設計表（2026-10-16）。
// 2026-12-13 使用者指示：敘述改回舊站原文。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東大街");
    set("long", @LONG
這裡是喬陰縣城的東大街﹐你的北邊是一棟紅瓦白牆的大屋﹐一塊杉木大匾上面寫著「山雩書院」四個古拙雄奇的草書﹐屋前一株大槐樹遮蔽了半個街道﹐南邊是一間賣紙筆墨硯等文具店鋪﹐這店開在這裡倒也挺會做生意。
LONG
    );
    set("exits", ([
        "west" : __DIR__"east_street1",
        "east" : __DIR__"east_street3",
    ]));
    set("map/area", "喬陰縣");
    setup();
    replace_program(ROOM);
}
