// /d/blackwind/npc/injured_man.c — 黑風山寨 NPC：受傷漢子（雜草堆）。
// 謎題：給他武魁龍轉（/d/npc/obj/dragon_pill），他說出自己是探子的經過，交出開地牢鐵門的鐵鑰匙，往深山離開。
// 台詞照舊站紀錄（拆成一句一行）。區域文件見 docs/AREA_BLACKWIND.md。

#include <ansi.h>
#include <npc.h>
inherit F_VILLAGER;

#define BUSY "blackwind/injured_man"

void create()
{
    seteuid(getuid());
    set_name("受傷漢子", ({ "injured man", "man" }));
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "male");
    set("age", 30);
    set("long", @LONG
一個渾身是傷的漢子，蜷縮在乾草堆裏，衣衫被血浸得發黑，氣息微弱，看來傷得不輕。
LONG
    );
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 捂著胸口的傷處﹐痛苦地呻吟了幾聲。" :),
    }));
    set_power("C");
    setup();
    carry_object("/obj/area/obj/cloth")->wear();
}

int accept_object(object who, object ob)
{
    if( base_name(ob) != "/d/npc/obj/dragon_pill" ) return 0;
    if( query_temp(BUSY) ) return 0;
    set_temp(BUSY, 1);
    call_out("drop_item", 1, ob);
    call_out("thank", 1, who, 0);
    return 1;
}

void drop_item(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}

void thank(object who, int step)
{
    object key;

    if( !objectp(who) || environment(who) != environment() ) {
        delete_temp(BUSY);
        return;
    }
    switch( step ) {
    case 0:
        command("say 感謝這位大俠救命之恩﹐我本是被派入黑風寨探查大將軍下落的探子﹐不料被發現﹐才會落到如此田地。");
        break;
    case 1:
        command("say 如果被知道我沒有死﹐他們一定不會善罷甘休的。");
        break;
    default:
        command("say 這把鐵鑰匙是我拼命搶到的﹐或許對你有幫助﹐就給你保管吧﹗");
        key = new("/d/blackwind/npc/obj/iron_key");
        if( objectp(key) && key->move(who) )
            message_vision("$N把鑰匙交給$n之後﹐轉身便往深山走去﹐不見身影了...\n", this_object(), who);
        else {
            if( objectp(key) ) key->move(environment());
            message_vision("$N把鑰匙放在地上之後﹐轉身便往深山走去﹐不見身影了...\n", this_object());
        }
        destruct(this_object());
        return;
    }
    call_out("thank", 1, who, step + 1);
}
