// /d/blackwind/valley.c — 黑風山寨（黑風寨）：山谷中。敘述：使用者提供的舊站敘述（「燒的」改「燒得」）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山谷中");
    set("long", @LONG
這裏是山谷之中，此處似乎是個很大的莊院，可惜歷經祝融之劫，整個莊院已殘破不堪，石堆所落下之處看來當是正門，前方一個極大的房間，應是莊院主廳，早已燒得不成樣了，細微的人聲隱約由廢墟裏傳來，大概有人在裏邊。
LONG
    );
    set("exits", ([
        "down" : __DIR__"rock_pile",
    ]));
    set("objects", ([
        __DIR__"npc/chang_ba" : 1,
        __DIR__"npc/hill_bandit" : 2,
    ]));
    set("detail/石堆", "你方才就是從這堆亂石上翻過來的﹐往下 (down) 便能回到山壁外頭。\n");
    set("map/area", "黑風寨");
    setup();
    replace_program(ROOM);
}
