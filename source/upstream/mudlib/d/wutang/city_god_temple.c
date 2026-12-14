// /d/wutang/city_god_temple.c — 五堂鎮（X12）。房間敘述依設計表需求擴寫。
// 2026-12-13 使用者指示：敘述改回舊站原文（順手改錯字）。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "城隍廟");
    set("long", @LONG
這是一間香火鼎盛的城隍廟﹐面前一尊一丈多高的城隍神像面目黑黝黝的﹐不知道是給香火燻黑的還是原本就黑的﹐五堂鎮這座城隍廟供奉的城隍爺據說是五百多年前的一位將軍﹐為了抵抗入侵的山妖而壯烈犧牲﹐神龕前有一塊石碑記載了這位將軍的事蹟﹐廟的出口在你的西邊。
LONG
    );
    set("exits", ([
        "west" : __DIR__"east_street4",
    ]));
    set("objects", ([
        __DIR__"npc/town_god" : 1,
        __DIR__"npc/old_woman" : 1,
    ]));
    set("no_fight", 1);
    set("map/area", "五堂鎮");
    setup();
    replace_program(ROOM);
}
