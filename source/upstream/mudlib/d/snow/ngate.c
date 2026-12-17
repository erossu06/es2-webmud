/*---
description: 山路，通往山上的道路。
author: Annihilator <taedlar@gmail.com>
---*/
inherit ROOM;

// 往北（野羊山）的盤查寫在房間裡（使用者指示，2026-12-17）：
// 房裡只要有清醒的官兵或武官，根基尚淺的人往北就會被攔下；
// 官兵、武官都打倒或引開後才放行。
#define GUARDS ({ "/d/snow/npc/garrison", "/d/snow/npc/lieutenant" })

int valid_leave(object me, string dir)
{
    object *guards;
    object guard;

    if( dir == "north" && me->query_level() < 10 ) {
        guards = filter(all_inventory(this_object()),
            (: member_array(base_name($1), GUARDS) >= 0
               && living($1) && $(me)->visible($1) :));
        if( sizeof(guards) ) {
            guard = guards[random(sizeof(guards))];
            guard->do_chat((: call_other, guard, "command",
                "say 野羊山最近有盜匪出沒﹐你們走別條路吧。" :));
            return notify_fail(guard->name() + "將你攔了下來。\n");
        }
    }
    return ::valid_leave(me, dir);
}

private void
create()
{
  set("short", "山路");
  set("long", @LONG
你現在正走在一條蜿蜒的山路上﹐往南不遠處可以看見許多人家和
房舍﹐往北則通往山上﹐山路兩旁長滿雜草﹐靠西的一面是山壁﹐東邊
是平緩的山坡﹐山坡盡頭是一片草地。
LONG
  );
  set("outdoors", "snow");
  set("connect-p", 1);
  set("exits", ([ /* sizeof() == 2 */
	"south" : __DIR__"nstreet2",
	"north" : "/d/goat/sroad1",   // 野羊山（2026-12-16，docs/AREA_GOAT.md）；官兵在場會攔（見 valid_leave）
  ]));
  set("objects", ([
	__DIR__"npc/garrison": 4,
	__DIR__"npc/lieutenant": 1,
	"/d/npc/ghost/tiger_thrall": 1,
  ]) );

    setup();
  set("map/area", "雪亭鎮");
}
