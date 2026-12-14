// /d/blackwind/instructor_home.c — 黑風山寨（黑風寨）：教頭居所。敘述：新寫（使用者確認，2026-12-14）。
// 武術教頭蕭秋山與蕭夫人同住，兩人都不主動攻擊。區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "教頭居所");
    set("long", @LONG
一道竹籬圍出小小的院落，籬邊斜倚著一排擦得雪亮的刀槍，與窗下幾盆細心照料的蘭草相映成趣。屋簷下晾著繡了一半的帕子，針線還別在上頭，屋裡飄出淡淡的檀香，掩去了山寨裡的血腥與酒氣，教人恍惚間忘了身在賊窩。
LONG
    );
    set("exits", ([
        "west" : __DIR__"banyan1",
    ]));
    set("objects", ([
        __DIR__"npc/hsiao_chu_san" : 1,
        __DIR__"npc/wife_hsiao" : 1,
    ]));
    set("map/area", "黑風寨");
    setup();
    replace_program(ROOM);
}
