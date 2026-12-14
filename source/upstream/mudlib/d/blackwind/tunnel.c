// /d/blackwind/tunnel.c — 黑風山寨（黑風寨）：地道。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "地道");
    set("long", @LONG
這是一條在山岩中鑿出的地道﹐頂上低得要彎著腰才能通過﹐石壁上每隔幾步插著一支將熄的火把。地道往東北延伸﹐盡頭處隱約傳來鐵鍊拖地的聲響﹐在狹窄的石壁間迴盪不絕。
LONG
    );
    set("exits", ([
        "up" : __DIR__"stone_steps",
        "northeast" : __DIR__"passage",
    ]));
    set("map/area", "黑風寨");
    set("map/layer", "地下");
    setup();
    replace_program(ROOM);
}
