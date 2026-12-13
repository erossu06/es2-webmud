// /d/blackwind/tea_shed.c — 黑風山寨（黑風山）：茶棚。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "茶棚");
    set("long", @LONG
茶棚是用幾根竹竿撐起的茅草頂，底下擺著三四張矮桌和長板凳，桌面被茶水浸得發黑。棚角一口大陶缸盛滿了涼茶，缸邊掛著一隻木勺，路過的挑夫與行商常在這裡歇腳，壓低了嗓子說著山上那夥人的傳聞。
LONG
    );
    set("exits", ([
        "out" : __DIR__"foothill",
    ]));
    set("map/area", "黑風山");
    setup();
    replace_program(ROOM);
}
