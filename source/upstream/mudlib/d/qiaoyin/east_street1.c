// /d/qiaoyin/east_street1.c — 喬陰縣（N10）。依使用者設計表（2026-10-16）。
// 2026-12-13 使用者指示：敘述改回舊站原文。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東大街");
    set("long", @LONG
這裡是喬陰縣城的東大街﹐往西是個廣場﹐從這裡就可以看到喬陰縣城著名的「樹王墳」﹐東大街上遠不如城南繁華﹐雖然少了幾分熱鬧﹐但是卻多了幾分書香﹐東大街上有兩家大書院﹐雖然比不上京城裡的紅玉書坊﹐但卻也曾為喬陰縣造就了不少出名的才子。
LONG
    );
    set("exits", ([
        "west" : __DIR__"tree_tomb",
        "east" : __DIR__"east_street2",
    ]));
    set("map/area", "喬陰縣");
    setup();
    replace_program(ROOM);
}
