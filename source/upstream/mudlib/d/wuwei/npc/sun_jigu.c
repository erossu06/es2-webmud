// sun_jigu.c — 孫積穀：武威軍營的軍需官，管軍械庫。
// 賣四套軍械（依軍階解鎖）、發軍餉（每增加一歲領一次，過了不補）、發軍槍與換槍、替軍槍取名。
// 設計見 docs/WUWEI_RANK_AND_GEAR.md、docs/AREA_WUWEI.md。
#include <npc.h>
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit F_VILLAGER;
inherit F_VENDOR;
inherit F_SOLDIER;   // 官兵：被殺時求援、同伴互助、官府記仇標記（2026-12-17）

// 各件軍械要求的最低軍階（武威制式 1、銳士 4、虎賁 6、鎮嶽 8）。
private mapping need_rank = ([
        "/d/wuwei/npc/obj/wuwei_helm" : 1,
        "/d/wuwei/npc/obj/wuwei_armor" : 1,
        "/d/wuwei/npc/obj/wuwei_bracers" : 1,
        "/d/wuwei/npc/obj/wuwei_leggings" : 1,
        "/d/wuwei/npc/obj/wuwei_boots" : 1,
        "/d/wuwei/npc/obj/wuwei_belt" : 1,
        "/d/wuwei/npc/obj/wuwei_pike" : 1,
        "/d/wuwei/npc/obj/elite_helm" : 4,
        "/d/wuwei/npc/obj/elite_armor" : 4,
        "/d/wuwei/npc/obj/elite_bracers" : 4,
        "/d/wuwei/npc/obj/elite_leggings" : 4,
        "/d/wuwei/npc/obj/elite_boots" : 4,
        "/d/wuwei/npc/obj/elite_belt" : 4,
        "/d/wuwei/npc/obj/elite_pike" : 4,
        "/d/wuwei/npc/obj/tiger_helm" : 6,
        "/d/wuwei/npc/obj/tiger_armor" : 6,
        "/d/wuwei/npc/obj/tiger_bracers" : 6,
        "/d/wuwei/npc/obj/tiger_leggings" : 6,
        "/d/wuwei/npc/obj/tiger_boots" : 6,
        "/d/wuwei/npc/obj/tiger_belt" : 6,
        "/d/wuwei/npc/obj/tiger_pike" : 6,
        "/d/wuwei/npc/obj/zhenyue_helm" : 8,
        "/d/wuwei/npc/obj/zhenyue_armor" : 8,
        "/d/wuwei/npc/obj/zhenyue_bracers" : 8,
        "/d/wuwei/npc/obj/zhenyue_leggings" : 8,
        "/d/wuwei/npc/obj/zhenyue_boots" : 8,
        "/d/wuwei/npc/obj/zhenyue_belt" : 8,
        "/d/wuwei/npc/obj/zhenyue_pike" : 8,
]);

void init()
{
    mixed mark = query("vendetta_mark");

    // 不追殺殺過官兵的人（使用者指示，2026-12-17）：系統在見面時（init）依記仇標記出手，
    // 這段期間暫時拿掉標記；標記本身保留，被殺時兇手照樣會被記仇。
    delete("vendetta_mark");
    ::init();
    set("vendetta_mark", mark);
    add_action("do_vendor_list", "list");
    add_action("do_rename", "rename");
}

void create()
{
    seteuid(getuid());
    set_name("孫積穀", ({ "sun jigu", "sun", "jigu" }));
    set("title", "軍需官");
    set_race("human");
    set_class("soldier");
    set_level(25);
    set("gender", "male");
    set("age", 45);
    set("long", "孫積穀是武威軍營的軍需官，管著軍械庫的一磚一瓦、一槍一甲，帳本記得比誰都清楚。營中的軍人可以向他領軍餉 (ask)、領軍槍，也可以買軍械 (list)。\n");
    set("merchandise", ([
        "/d/wuwei/npc/obj/wuwei_helm" : 20,
        "/d/wuwei/npc/obj/wuwei_armor" : 20,
        "/d/wuwei/npc/obj/wuwei_bracers" : 20,
        "/d/wuwei/npc/obj/wuwei_leggings" : 20,
        "/d/wuwei/npc/obj/wuwei_boots" : 20,
        "/d/wuwei/npc/obj/wuwei_belt" : 20,
        "/d/wuwei/npc/obj/wuwei_pike" : 20,
        "/d/wuwei/npc/obj/elite_helm" : 20,
        "/d/wuwei/npc/obj/elite_armor" : 20,
        "/d/wuwei/npc/obj/elite_bracers" : 20,
        "/d/wuwei/npc/obj/elite_leggings" : 20,
        "/d/wuwei/npc/obj/elite_boots" : 20,
        "/d/wuwei/npc/obj/elite_belt" : 20,
        "/d/wuwei/npc/obj/elite_pike" : 20,
        "/d/wuwei/npc/obj/tiger_helm" : 20,
        "/d/wuwei/npc/obj/tiger_armor" : 20,
        "/d/wuwei/npc/obj/tiger_bracers" : 20,
        "/d/wuwei/npc/obj/tiger_leggings" : 20,
        "/d/wuwei/npc/obj/tiger_boots" : 20,
        "/d/wuwei/npc/obj/tiger_belt" : 20,
        "/d/wuwei/npc/obj/tiger_pike" : 20,
        "/d/wuwei/npc/obj/zhenyue_helm" : 20,
        "/d/wuwei/npc/obj/zhenyue_armor" : 20,
        "/d/wuwei/npc/obj/zhenyue_bracers" : 20,
        "/d/wuwei/npc/obj/zhenyue_leggings" : 20,
        "/d/wuwei/npc/obj/zhenyue_boots" : 20,
        "/d/wuwei/npc/obj/zhenyue_belt" : 20,
        "/d/wuwei/npc/obj/zhenyue_pike" : 20,
    ]));
    set_power("B");
    setup();
    carry_object("/d/npc/obj/leather_armor")->wear();
    carry_object("/d/npc/obj/helmet")->wear();
    carry_object("/d/npc/obj/clothboot")->wear();
}

int accept_fight() { return 0; }

// 村民檔與官兵檔都有 accept_kill()，明確指定用官兵版本（被殺時求援、同伴互助），避免編譯警告。
void accept_kill(object ob) { soldier::accept_kill(ob); }

// 只有武威軍營的軍人買得到軍械；軍階不夠買不了高階裝備。
varargs mixed affirm_merchandise(object buyer, string what, int amount)
{
    mixed item;
    int r;

    item = ::affirm_merchandise(buyer, what, amount);
    if( !stringp(item) ) return item;
    if( buyer->query("custom_faction") != FACTION ) {
        command("say 軍械只賣給武威營的自家人，您請回吧。");
        return notify_fail("");
    }
    r = RANK_D->query_rank(buyer);
    if( r < need_rank[item] ) {
        command("say 這套裝備是給再高一階的弟兄備的，您還得多立些功勞。");
        return notify_fail("");
    }
    return item;
}

private object find_pike(object who)
{
    object ob;

    foreach(ob in all_inventory(who))
        if( ob->query("army_pike") && ob->query_owner_id() == who->query("id") ) return ob;
    return 0;
}

private void issue_pike(object who, int stage)
{
    object pike;

    pike = new(ARMY_PIKE);
    pike->set_stage(stage);
    pike->set_owner(who);
    if( !pike->move(who) ) {
        destruct(pike);
        command("say 您身上拿不動了，先放下些東西再來。");
        return;
    }
    who->set("wuwei/spear/issued", 1);
    pike->refresh_name();   // 套用玩家自己取的槍名
}

void accept_inquiry(object who, string key)
{
    object pike;
    int r, stage, age;

    if( who->query("custom_faction") != FACTION ) {
        command("say 軍中的事，只和武威營的自家人說。");
        return;
    }
    r = RANK_D->query_rank(who);
    RANK_D->refresh_title(who);

    switch( key ) {
    case "軍餉":
    case "餉":
    case "salary":
        age = who->query("age");
        if( age <= who->query("wuwei/pay_age") ) {
            command("say 今年的餉您已經領過了，等明年再來吧。");
            return;
        }
        who->set("wuwei/pay_age", age);
        RANK_D->pay_salary(who, r);
        command("say 這是本歲的軍餉，您按軍階領好。");
        tell_object(who, CYN + "孫積穀把一筆軍餉（" + RANK_D->salary_text(r) + "）交到你手上。\n" NOR);
        return;
    case "軍槍":
    case "槍":
    case "pike":
        stage = RANK_D->spear_stage(r);
        pike = find_pike(who);
        if( !pike ) {
            if( !who->query("wuwei/spear/issued") ) {
                message_vision(CYN "孫積穀從架上取下一桿長槍，在槍桿尾端烙上$N的軍籍。\n" NOR, who);
                command("say 這桿槍從今往後歸您，生死不離身，您給它取個名字吧 (rename <槍名>)。");
            } else
                command("say 槍丟了？軍法可不輕饒，這回算您運氣，下不為例。");
            issue_pike(who, stage);
            return;
        }
        if( pike->query_stage() >= stage ) {
            command("say 您這桿槍正配得上您現在的軍階，不必換。");
            return;
        }
        if( pike->query("equipped") ) pike->unequip();
        destruct(pike);
        command("say 恭喜升了階，這桿新槍配得上您的身分，舊的我收回去。");
        issue_pike(who, stage);
        return;
    default:
        command("say 您要領軍餉、領軍槍，還是買軍械？");
    }
}

// 替軍槍取名：rename <槍名>，限 2～6 個中文字。
int do_rename(string arg)
{
    object who = this_player(), pike;
    string ch;
    int width, n;

    if( !arg ) return notify_fail("您要給槍取什麼名字？\n");
    if( who->query("custom_faction") != FACTION ) return 0;
    if( !(pike = find_pike(who)) )
        return notify_fail("您身上沒有軍槍，先去領一桿吧。\n");
    foreach(ch in explode(arg, "")) {
        if( strlen(ch) == 1 )
            return notify_fail("槍名只能用中文字。\n");
        width += 2;
        n++;
    }
    if( n < 2 || n > 6 )
        return notify_fail("槍名要二到六個中文字，想一個響亮一點的。\n");
    seteuid(getuid());
    who->set("wuwei/spear/name", arg);
    pike->refresh_name();
    command("say 好名字，從今往後這桿槍就叫「" + arg + "」。");
    return 1;
}
