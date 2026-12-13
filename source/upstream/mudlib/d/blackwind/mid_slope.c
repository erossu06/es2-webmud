// /d/blackwind/mid_slope.c — 黑風山寨（黑風山）：半山腰。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "半山腰");
    set("long", @LONG
這裡地勢較為平坦，周圍草木似乎是特別種植的，整理得相當美觀，而且從四周傳來陣陣悅耳鳥鳴聲，奇怪的是這裡霧氣並不濃。
LONG
    );
    set("exits", ([
        "westdown" : __DIR__"up_path",
        "northup" : __DIR__"summit",
    ]));
    set("map/area", "黑風山");
    setup();
    replace_program(ROOM);
}
