// /d/blackwind/kitchen.c — 黑風山寨（黑風寨）：山寨伙房。敘述：新寫（使用者確認，2026-12-14）。
// 老廚子王品在這裡賣吃食與燒刀子。區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山寨伙房");
    set("long", @LONG
一間寬敞的伙房，幾口大灶一字排開，灶膛裡的柴火終年不熄，燻得四壁一片焦黑。樑上掛滿風乾的臘肉與成串的辣椒，案板上的刀工卻細得出奇，蔥絲薑末切得根根分明。鍋裡飄出的香氣直往鼻子裡鑽，連寨裡最兇的漢子路過都忍不住探頭張望。
LONG
    );
    set("exits", ([
        "east" : __DIR__"banyan1",
    ]));
    set("objects", ([
        __DIR__"npc/wang_pin" : 1,
    ]));
    set("map/area", "黑風寨");
    setup();
    replace_program(ROOM);
}
