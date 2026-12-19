// /d/arena/path.c — 往武威營擂台的林間小路（喬陰東郊林間道往東）。敘述：新寫（使用者確認，2026-12-19）。
// 區域文件見 docs/AREA_ARENA.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "林間小路");
    set("long", @LONG
林間道往東岔出一條小路，路面被往來的人踩得結實平整，兩旁的樹木都修剪過，枝葉不再橫生擋道。路邊立著一根木樁，上頭釘了塊木牌，墨跡已經有些斑駁，依稀看得出「武威營擂台」幾個大字。
LONG
    );
    set("exits", ([
        "west" : "/d/qiaoyin_east/fork",
        "east" : __DIR__"slope",
    ]));
    set("detail/木牌", "木牌上的字是用墨寫的，風吹雨打之下已經褪得斑駁，只看得出「武威營擂台」幾個大字，底下畫了一支指向東邊的箭頭。");
    set("map/area", "喬陰東郊");
    setup();
    replace_program(ROOM);
}
