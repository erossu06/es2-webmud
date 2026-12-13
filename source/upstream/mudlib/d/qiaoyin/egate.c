// /d/qiaoyin/egate.c — 喬陰縣（T10）。依使用者設計表（2026-10-16）。
// 2026-12-13 使用者指示照舊站改回東大街最東一格：敘述全文引用舊站，往北是三畏先生的精舍（正廳）。
// 檔名沿用 egate，避免玩家存檔與其他區域的路徑失效。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東大街");
    set("long", @LONG
這裡是喬陰縣城的東大街﹐你的北邊是間花樹扶疏的精舍﹐是羿北名士三畏先生的居所﹐南邊則是三畏先生授課的「天水齋」﹐喬陰縣城的居民對這樣一位大文士住在城裡都十分引以為傲﹐因此來到三畏先生的居所跟書院左進都不敢喧嘩﹐連縣官到此也都下馬步行﹐口稱學生﹐由此可見三畏先生受人敬重的程度。
LONG
    );
    set("exits", ([
        "west" : __DIR__"east_street3",
        "north" : __DIR__"fonxan_hall",
        "northeast" : "/d/qiaoyin_east/outside",
    ]));
    set("map/area", "喬陰縣");
    setup();
    replace_program(ROOM);
}
