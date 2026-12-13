// /d/qiaoyin/west_street4.c — 喬陰縣（J10）。依使用者設計表（2026-10-16）。
// 2026-12-13 使用者指示：敘述改回舊站原文。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西大街");
    set("long", @LONG
這裡是喬陰縣城的西大街﹐你的東邊不遠處就是喬陰縣著名的樹王墳﹐這條大街上都是一些高大的宅院﹐往西直走可以通往縣府衙門﹐大街兩旁種了不少高大的柏樹。
LONG
    );
    set("exits", ([
        "west" : __DIR__"west_street3",
        "east" : __DIR__"tree_tomb",
    ]));
    set("map/area", "喬陰縣");
    setup();
    replace_program(ROOM);
}
