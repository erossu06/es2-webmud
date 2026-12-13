// /d/graveyard/grave10.c — 亂葬崗（B8）。新增房間，敘述：使用者提供原文（2026-12-13）。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "亂葬崗");
    set("long", @LONG
這裡是亂葬崗上的一條小路﹐東邊遠處有一個破舊的小石亭﹐小路
往西北邊通往一處山坳﹐可以離開這個亂葬崗﹐南邊是一片茂密的草叢
﹐草叢再過去是一片密林。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "east" : __DIR__"grave8",
        "northwest" : "/d/taiyi/gate",   // 太乙觀觀門（使用者指示，2026-12-13）
    ]));
    set("map/area", "亂葬崗");
    setup();
    replace_program(ROOM);
}
