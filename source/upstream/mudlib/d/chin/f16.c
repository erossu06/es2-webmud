// /d/chin/f16.c — 雜物倉（F16）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

/* 雜物倉往北通往傳武廳（F14）的暗道：內書房（N30）轉過筆筒、身上有記號（chin/pen_rolled）的人才看得見、走得過。
   記號在走進傳武廳時清掉（f14.c）；跟著沒記號的人，帶頭的人往北走不過去時，跟隨者的記號也一起失效。 */
void init()
{
    ::init();
    add_action("do_north", "go");
    add_action("do_north", "north");
}

int do_north(string arg)
{
    object me = this_player(), ob;
    string dir = query_verb() == "go" ? arg : query_verb();

    if( dir != "north" || me->query_temp("chin/pen_rolled") ) return 0;
    foreach(ob in all_inventory(this_object()))
        if( ob != me && ob->query_leader() == me ) ob->delete_temp("chin/pen_rolled");
    return 0;
}

varargs mixed query(string prop, int raw)
{
    mixed data = ::query(prop, raw);
    object me = this_player();
    mapping shown;
    string dir;

    if( raw || (objectp(me) && me->query_temp("chin/pen_rolled")) ) return data;
    if( prop == "exits/north" ) return 0;
    if( prop == "exits" && mapp(data) ) {
        shown = ([]);
        foreach(dir in keys(data))
            if( dir != "north" ) shown[dir] = data[dir];
        return shown;
    }
    return data;
}

void create()
{
    set("short", "雜物倉");
    set("long", @LONG
這是間充滿霉味的小房間，除了滿地無用的雜物外……突然你仔細一瞧竟發現北邊隱約露出一個小小暗暗的通道！
LONG
    );
    set("exits", ([
        "north" : __DIR__"f14",
        "up" : __DIR__"r20",
    ]));
    set("objects", ([
        "/d/chin/npc/tiny_mouse" : 3,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
}
