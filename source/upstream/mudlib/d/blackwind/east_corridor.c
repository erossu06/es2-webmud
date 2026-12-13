// /d/blackwind/east_corridor.c — 黑風山寨（黑風寨）：東側廂道。敘述：舊站敘述。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_push", ({ "push", "move", "touch" }));
}

int do_push(string arg)
{
    object me = this_player();

    if( arg == "麒麟油燈" ) {
        message_vision("$N一個翻身單手輕輕推動了麒麟油燈﹐結果東邊廂門慢慢移開了﹐$N慢慢走了進去。\n", me);
        me->move(__DIR__"east_chamber");
        return 1;
    }
    if( arg == "青龍油燈" ) {
        message_vision("$N雙手輕輕推了推青龍油燈﹐結果西邊廂門慢慢移開了﹐$N慢慢走了進去。\n", me);
        me->move(__DIR__"west_chamber");
        return 1;
    }
    if( arg == "鳳凰油燈" ) {
        write("你推了推鳳凰油燈﹐它卻文風不動。\n");
        return 1;
    }
    return 0;
}

void create()
{
    set("short", "東側廂道");
    set("long", @LONG
這裡是一處用木板鋪成的走道，兩旁有幾間廂房，兩側牆壁上掛著幾盞照明用的油燈，一閃一閃地更顯得詭異。
LONG
    );
    set("exits", ([
        "north" : __DIR__"courtyard",
        "southwest" : __DIR__"side_yard",
    ]));
    set("detail/油燈", "仔細一瞧, 每盞油燈上面都刻著不同的形狀, 有麒麟、青龍、鳳凰, 每盞高度不盡相同, 照亮了整條廂道。\n");
    set("detail/麒麟油燈", "麒麟油燈的高度比較高, 照得屋頂通紅, 你可以試著移動 (push) 它。\n");
    set("detail/青龍油燈", "青龍油燈約五米高, 光線由眼睛射出, 相當炫麗, 你可以試著移動 (push) 它。\n");
    set("detail/鳳凰油燈", "鳳凰油燈掛得最低﹐燈座雕成一隻展翅的鳳凰﹐燈火映得鳳尾流光閃爍﹐伸手推了推卻文風不動。\n");
    set("map/area", "黑風寨");
    setup();
}
