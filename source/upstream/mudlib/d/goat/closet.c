// /d/goat/closet.c — 野羊山：隔間。敘述：新寫。
// 區域文件見 docs/AREA_GOAT.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "隔間");
    set("long", @LONG
這是木屋後頭隔出來的一小間﹐低矮得讓人站不直身子。角落堆著發霉的稻草與幾件看不出原色的舊衣﹐一股說不出的酸腐氣味悶在屋裏頭﹐怎麼也散不出去﹐叫人一刻也不想多待。
LONG
    );
    set("exits", ([
        "out" : __DIR__"hut2",
    ]));
    set("map/area", "野羊山");
    setup();
    replace_program(ROOM);
}
