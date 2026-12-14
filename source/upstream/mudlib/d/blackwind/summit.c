// /d/blackwind/summit.c — 黑風山寨（黑風山）：山頂。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山頂");
    set("long", @LONG
這裡已經是這座山的最頂端了，陣陣刺骨的寒風迎面吹來，冷風夾帶著黑色沙粒，使得四周的景物一片朦朧，無法辨識，你最好還是趕快下山去吧，免得遭遇不測。
LONG
    );
    set("exits", ([
        "southdown" : __DIR__"mid_slope",
        "north" : __DIR__"summit_path",
    ]));
    set("objects", ([
        __DIR__"npc/bandit_rough" : 1,
    ]));
    set("map/area", "黑風山");
    setup();
    replace_program(ROOM);
}
