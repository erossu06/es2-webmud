// /d/goat/cliff_top.c — 野羊山：峭壁。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "峭壁");
    set("long", @LONG
攀上峭壁﹐眼前是一片不大的平台﹐山風呼呼地颳著﹐身後的鐵鍊仍在微微晃動。平台盡頭是一個大山洞﹐洞口被人修得相當平整﹐四周石面上留著斧鑿的痕跡﹐洞裏隱約飄出一股焦臭味。
LONG
    );
    set("outdoors", "goat");
    set("exits", ([
        "north" : __DIR__"yard",
        "down" : __DIR__"cliff",
    ]));
    set("map/area", "野羊山");
    set("map/layer", "峭壁上");
    setup();
    replace_program(ROOM);
}
