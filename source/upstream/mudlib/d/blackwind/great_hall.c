// /d/blackwind/great_hall.c — 黑風山寨（黑風寨）：黑風寨大廳。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "黑風寨大廳");
    set("long", @LONG
你來到了黑風寨大廳，擺設得相當堂皇，沿著地上鋪的紅地毯往前走去便是一個披上虎皮的大座位，座位後面的牆上龍飛鳳舞地題了斗大『黑風』兩字，兩旁各有三張金色椅，椅子與椅子之間夾放著一張小方桌，大廳四周的大樑柱上刻有姿態不同的龍，顯得相當氣派。
LONG
    );
    set("exits", ([
        "out" : __DIR__"banyan2",
    ]));
    set("objects", ([
        __DIR__"npc/yen_kuang_phon" : 1,
        __DIR__"npc/hall_guard" : 4,
    ]));
    set("map/area", "黑風寨");
    setup();
    replace_program(ROOM);
}
