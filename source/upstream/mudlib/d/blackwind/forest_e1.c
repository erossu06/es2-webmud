// /d/blackwind/forest_e1.c — 黑風山寨（黑森林）：森林中。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
林木在這裡稍稍稀疏了些﹐地上鋪著厚厚一層落葉﹐踩上去沙沙作響。幾株老樹的樹幹上留著刀斧砍過的舊痕﹐像是有人曾在此開路做記號﹐只是記號早已被青苔掩去大半。
LONG
    );
    set("exits", ([
        "west" : __DIR__"forest_w2",
        "north" : __DIR__"forest_e2",
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
