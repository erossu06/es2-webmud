// /d/blackwind/up_path.c — 黑風山寨（黑風山）：上山小徑。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "上山小徑");
    set("long", @LONG
上山小路愈來愈窄小，這裡只能容許兩人擦肩而過的寬度，兩旁皆是峭壁，若是在此交戰，確是易守難攻的地勢，到這裡已經望不見山下了，到處都被白茫茫霧氣所掩蓋住了。
LONG
    );
    set("exits", ([
        "southdown" : __DIR__"hill_road",
        "eastup" : __DIR__"mid_slope",
    ]));
    set("map/area", "黑風山");
    setup();
    replace_program(ROOM);
}
