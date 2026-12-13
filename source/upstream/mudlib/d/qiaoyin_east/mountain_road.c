// /d/qiaoyin_east/mountain_road.c — 喬陰東郊（H10）。依使用者設計表（2026-11-16）。
// 2026-12-13 使用者指示：這格就是舊站的山坡道，房名、敘述改用舊站（修錯字）；往奉茶亭改為 westup。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山坡道");
    set("long", @LONG
這段路是沿著北方的黑山和西南邊的山丘間稜線而闢，翻過這個山丘便接近喬陰縣了。這邊已經快出黑森林的範圍，周遭的樹逐漸減少，山丘頂上遠遠可看到一間小道觀，望向東南方則看到山丘逐漸的隱沒於森林之中，隱隱可看到一股水氣從中升起。
LONG
    );
    set("exits", ([
        "westup" : __DIR__"outside",
        "eastdown" : __DIR__"fork",
    ]));
    set("map/area", "喬陰東郊");
    setup();
    replace_program(ROOM);
}
