// /d/goat/npc/smith_chin.c — 野羊山鐵匠鋪的鐵匠秦老（使用者定案，2026-12-16，docs/AREA_GOAT.md）。
// 刑天族、武者、雪吟莊武功、S 級。不說話只做事，不參與打家劫舍。
// 霜墨帶在身上不裝備；有人對他出手時才開口並拿起霜墨。強行催谷再戰一次（共用恢復機制）。
// 雪吟莊武功由門派自動技能給（深空刀法、凌潮心法、天邪神功），不施展天邪虎嘯。
#include <npc.h>
#include <ansi.h>

inherit F_FIGHTER;

#define DRAWN "smith_chin/drawn"

void create()
{
    seteuid(getuid());
    set_name("秦老", ({ "chin lao", "chin", "smith" }));
    set("title", "鐵匠");
    set_race("headless");
    set_class("fighter");
    set_level(65);
    set("gender", "male");
    set("age", 65);
    set("long", "一個身形魁梧的老鐵匠﹐赤著上身﹐一身筋肉虯結如老樹盤根﹐只顧埋頭打鐵﹐一句話也不說。\n");
    set("custom_faction", "fighter.snow");   // 雪吟莊（docs/martial_arts/門派武功對照表.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 掄起鐵鎚﹐叮叮噹噹地敲打著一塊燒得通紅的鐵坯。" :),
    }));
    set_power("S");
    setup();
    set_recovery(1);   // 強行催谷再戰一次（共用機制，見 std/char/npc.c）
    set("recovery_msg",
        HIR "\n$N低吼一聲﹐強行催谷真氣﹐滿身筋肉一塊塊鼓了起來﹐竟又抖擻起精神再戰。\n\n" NOR);
    carry_object("/d/goat/npc/obj/rime_blade");   // 霜墨：平時不裝備
    carry_object("/custom/armor/leg/leather_leggings")->wear();
    carry_object("/custom/armor/waist/topaz_belt")->wear();
}

// 有人對他出手：開口說話，同時拿起霜墨（只說一次）。
void provoked()
{
    object blade;

    if( query_temp(DRAWN) || !living(this_object()) ) return;
    set_temp(DRAWN, 1);
    command("say 老夫避世到這山上﹐只求一口安穩飯﹐你非要這樣逼我﹖");
    if( objectp(blade = present("rime dark blade", this_object())) )
        blade->wield();
}

void kill_ob(object ob)
{
    ::kill_ob(ob);
    if( objectp(ob) && is_fighting(ob) ) provoked();
}

void fight_ob(object ob)
{
    ::fight_ob(ob);
    if( objectp(ob) && is_fighting(ob) ) provoked();
}
