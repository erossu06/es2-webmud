// /d/chin/j48.c — 綠沼（J48）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_touch", "touch");
}

/* touch 綠沼：身上帶著古牆內霧氣記號（chin/green_mist，Z12 immerse）的人才引得出鬼臉蟾；
   廚燒七訣任務（2026-12-11），擊殺後取毒蛤肉交給大廚房的老莫。
   每一輪重生（房間重置）只出現一隻（使用者定案，2026-12-13）：
   - 真的叫出鬼臉蟾，霧氣記號才用掉；
   - 這一輪的已經被殺，或還蹲在綠沼邊，摸了不會再出來，記號保留。 */
#define TOAD "/d/chin/npc/ghost_toad"

object toad;        // 這一輪叫出來的鬼臉蟾
int toad_spawned;   // 這一輪已經叫出過

int do_touch(string arg)
{
    object me = this_player();

    if( arg != "綠沼" ) return notify_fail("你要摸什麼？\n");
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    message("vision", me->name() + "伸手按向綠沼的表面。\n", this_object(), ({ me }));
    if( !me->query_temp("chin/green_mist") ) {
        tell_object(me, "你把右手按在綠沼的表面……泥底似乎有什麼東西在蠢動，卻始終不肯冒出頭來。\n");
        return 1;
    }
    if( objectp(toad) && environment(toad) == this_object() ) {
        tell_object(me, "你把右手按在綠沼的表面……鬼臉蟾就蹲在一旁，鼓著肚子死死地瞪著你。\n");
        return 1;
    }
    if( toad_spawned ) {
        tell_object(me, "你把右手按在綠沼的表面……泥沼一片死寂，只有幾個氣泡懶懶地冒上來，沼底的毒物似乎才剛被除去。\n");
        return 1;
    }
    tell_object(me, "你把右手按在綠沼的表面……你似乎感到有什麼東西爬上了你的手背！\n");
    toad = new(TOAD);
    toad->move(this_object());
    toad_spawned = 1;
    tell_room(this_object(), "一隻鬼臉蟾從泥沼裡爬了出來！\n");
    me->delete_temp("chin/green_mist");
    tell_object(me, "盤踞在你胸口的那股綠色霧氣隨即散了開去，再也感覺不到了。\n");
    return 1;
}

/* 房間重置就是新的一輪：上一隻已經死了，下一個人才引得出新的。
   上一隻還活著就留著，這一輪仍算牠。 */
void reset()
{
    ::reset();
    if( !objectp(toad) ) toad_spawned = 0;
}


void create()
{
    set("short", "綠沼");
    set("long", @LONG
你使出九牛二虎之力朝這裡鑽了進來，你發現這裡的青霉味更加重了。你伸手可及的地面上有著一窪看來並不很深的綠色泥沼，濃厚難聞的青霉味便是從那裡傳來……泥沼的周圍有著一些小動物的屍體與骸骨，這種景象加上難以忍受的霉臭不禁令你感到有些可怖！
LONG
    );
    set("detail/綠沼", "一潭深綠色的臭泥沼，你看不出它有多深……若你膽子夠大可以試著去觸碰 (touch) 它。");
    set("exits", ([
        "southeast" : __DIR__"l50",
    ]));
    set("map/area", "青邪宮");
    setup();
}
