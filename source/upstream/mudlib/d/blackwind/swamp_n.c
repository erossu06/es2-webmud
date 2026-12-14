// /d/blackwind/swamp_n.c — 黑風山寨（黑森林）：森林中。敘述：新寫。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "森林中");
    set("long", @LONG
沼澤北邊的林地漸漸乾硬起來﹐粗大的樹根像蟒蛇般在地面上盤繞﹐縫隙間積著一窪窪黑水。高處的枝椏間不時傳來吱吱的叫聲﹐抬頭只見枝葉晃動﹐卻看不清是什麼東西。
LONG
    );
    set("exits", ([
        "south" : __DIR__"swamp",
        "north" : __DIR__"forest_e1",
    ]));
    set("objects", ([
        __DIR__"npc/macaque" : 4,
    ]));
    set("map/area", "黑森林");
    setup();
    replace_program(ROOM);
}
