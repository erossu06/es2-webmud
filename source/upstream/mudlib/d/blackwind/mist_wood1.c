// /d/blackwind/mist_wood1.c — 黑風山寨（黑風山）：森林。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林");
    set("long", @LONG
小徑旁的樹林裏霧氣繚繞﹐淡白的霧貼著地面緩緩流動﹐幾步之外的樹幹便只剩一團模糊的黑影。林間的泥地被拱得坑坑洞洞﹐落葉翻得亂七八糟﹐像是有什麼野獸常在這裡覓食。
LONG
    );
    set("exits", ([
        "west" : __DIR__"forest_path",
    ]));
    set("objects", ([
        __DIR__"npc/wild_boar" : 4,
    ]));
    set("map/area", "黑風山");
    setup();
    replace_program(ROOM);
}
