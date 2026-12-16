// /d/goat/path1.c — 野羊山：山寨。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

// 從寨裡往南出寨門不必出示信物（使用者定案，2026-12-16）；記下來讓寨門那間不再喊話。
int valid_leave(object me, string dir)
{
    if( dir == "south" && objectp(me) ) me->set_temp("goat/leaving_gate", 1);
    return ::valid_leave(me, dir);
}

void create()
{
    set("short", "山寨");
    set("long", @LONG
進了寨門是一條夯土通道﹐兩旁用木樁圍出簡陋的籬笆﹐籬笆上晾著幾件破衣裳與兩張沒鞣好的羊皮﹐散出一股腥羶味。地上隨手扔著酒罈與啃剩的骨頭﹐看得出寨裏的人原本過得頗為散漫。
LONG
    );
    set("outdoors", "goat");
    set("exits", ([
        "northeast" : __DIR__"path2",
        "south" : __DIR__"gate",
    ]));
    set("objects", ([
        __DIR__"npc/fierce_bandit" : 2,
    ]));
    set("map/area", "野羊山");
    setup();
}
