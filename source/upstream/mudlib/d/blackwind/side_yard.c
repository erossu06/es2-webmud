// /d/blackwind/side_yard.c — 黑風山寨（黑風寨）：偏院。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "偏院");
    set("long", @LONG
這是一處僻靜的偏院﹐地上鋪著青石板﹐縫隙裏冒出幾叢雜草﹐看來平日少有人走動。院牆邊堆著幾口蒙了灰的木箱﹐東北角一道窄門通往一排廂房﹐門後隱約透出昏黃的燈光。
LONG
    );
    set("exits", ([
        "southwest" : __DIR__"banyan2",
        "northeast" : __DIR__"east_corridor",
    ]));
    set("map/area", "黑風寨");
    setup();
    replace_program(ROOM);
}
