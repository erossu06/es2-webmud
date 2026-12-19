// tsung_dingyuan.c — 宗定遠：武威軍營的主將（武威軍大都護），在中軍大帳。
// 兵器是唯一的歲痕槍；歲痕槍被玩家拿走（還在世上）時，重生就改拿百煉鐵槍（照蔚楓的寫法）。
#include <npc.h>
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit F_VILLAGER;
inherit F_SOLDIER;   // 官兵：被殺時求援、同伴互助、官府記仇標記（2026-12-17）

void create()
{
    object pike;

    seteuid(getuid());
    set_name("宗定遠", ({ "tsung dingyuan", "tsung", "dingyuan" }));
    set("title", "武威軍大都護");
    set_race("human");
    set_class("soldier");
    set_level(50);
    set("gender", "male");
    set("age", 52);
    set("long", "宗定遠是武威軍營的主將，鎮守京畿南路十餘年，鬢邊已見霜色，一雙眼睛卻依舊沉靜銳利，不怒而威。\n");
    set_power("A");
    setup();
    carry_object("/d/qiaoyin/npc/obj/battle_helm")->wear();
    carry_object("/d/qiaoyin/npc/obj/battle_armor")->wear();
    carry_object("/d/npc/obj/iron_girth")->wear();
    carry_object("/d/npc/obj/steel_boots")->wear();
    // 歲痕槍是唯一的一把；被玩家拿走（還在世上）時，主將重生就改拿百煉鐵槍。
    pike = carry_object("/d/wuwei/npc/obj/suihen_pike");
    if( !objectp(pike) || environment(pike) != this_object() )
        pike = carry_object("/d/wuwei/npc/obj/bailian_pike");
    if( objectp(pike) ) pike->wield("twohanded pike");
}

int accept_fight() { return 0; }

// 村民檔與官兵檔都有 accept_kill()，明確指定用官兵版本（被殺時求援、同伴互助），避免編譯警告。
void accept_kill(object ob) { soldier::accept_kill(ob); }

// 武威軍營的軍人第一次來見：一句話；軍階到了都督再勉勵一句。
void init()
{
    object who = this_player();

    mixed mark = query("vendetta_mark");

    // 不追殺殺過官兵的人（使用者指示，2026-12-17）：系統在見面時（init）依記仇標記出手，
    // 這段期間暫時拿掉標記；標記本身保留，被殺時兇手照樣會被記仇。
    delete("vendetta_mark");
    ::init();
    set("vendetta_mark", mark);
    if( !userp(who) || who->query("custom_faction") != FACTION ) return;
    if( !who->query("wuwei/met_commander") ) {
        who->set("wuwei/met_commander", 1);
        call_out("greet", 1, who);
    } else if( RANK_D->query_rank(who) >= 10 && !who->query("wuwei/told_top_rank") ) {
        who->set("wuwei/told_top_rank", 1);
        call_out("greet_top", 1, who);
    }
}

void greet(object who)
{
    if( !objectp(who) || environment(who) != environment() ) return;
    command("emote 抬眼打量你，目光沉靜。");
    command("say 武威營規矩多，既來了就守好。");
}

void greet_top(object who)
{
    if( !objectp(who) || environment(who) != environment() ) return;
    command("say 到了這一階，營裡再沒有人比你功勞大了，好自為之。");
}
