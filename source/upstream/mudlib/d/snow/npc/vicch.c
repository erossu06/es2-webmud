// /d/snow/npc/vicch.c — 恨無敵（Vicch）：扮成玩家模樣、四處遊走、見人就下殺手的冷梅莊弟子。
// 設計見 docs/NPC_VICCH.md（使用者指定，2026-12-19）。
//
// - 外觀照玩家：稱號「冷梅莊弟子」、刑天、男性、四十歲，不寫敘述（玩家沒有 describe 時的樣子）。
// - 只用空手慈顏除障手；內功寒梅心法、閃躲梅影身法。
// - 每 1 tick 往隨機出口走一步；禁止打鬥的房間直接走過。
// - 走到有玩家的房間：hmm、smirk、pk 各隔 1 tick，再隨機挑一位玩家下殺手；
//   打死了接著挑下一位，房間清空才繼續走。
// - 世上只有一個；死後滿三十分鐘，輪流在雪亭鎮廣場西邊、五堂鎮客棧重生，由客棧大堂（/d/snow/inn_hall）負責。
#include <npc.h>

inherit F_FIGHTER;

#define INN      "/d/snow/inn_hall"
#define T_ROOM   "vicch/room"     // 暫存：目前打招呼到哪個房間
#define T_STEP   "vicch/step"     // 暫存：0 hmm、1 smirk、2 pk、3 之後直接下殺手
#define T_PREY   "vicch/prey"     // 暫存：pk 時對著的那位玩家
#define TICK     2                // 1 tick = 2 秒

private string *weapons = ({
    "/custom/weapon/sword/charm_sword",            // 追月流星劍
    "/custom/weapon/sword/sword_of_dragon_tears",  // 泣龍怨
    "/d/wutang/npc/obj/warlord_blade",             // 戰神劈天刀
    "/custom/weapon/blunt/whirlwind_blunt",        // 旋風流星槌
    "/custom/weapon/axe/dragon_killer_axe",        // 斬龍斧
});

private void carry_amount(string file, int amount)
{
    object ob = new(file);

    if( !objectp(ob) ) return;
    ob->set_amount(amount);
    if( !ob->move(this_object()) ) destruct(ob);
}

void create()
{
    seteuid(getuid());
    set_name("恨無敵", ({ "vicch" }));
    set("title", "冷梅莊弟子");
    set_race("headless");
    set_class("fighter");
    set_level(70);
    set("gender", "male");
    set("age", 40);
    set("custom_faction", "fighter.lunmay");   // 冷梅莊
    // 不寫 long：look 時跟沒有 describe 的玩家一樣。

    set_attr("str", 45);
    set_attr("cor", 44);
    set_attr("int", 30);
    set_attr("spi", 20);
    set_attr("cps", 50);
    set_attr("dex", 44);
    set_attr("con", 48);
    set_attr("wis", 20);

    set_skill("unarmed", 190);
    set_skill("buddha_zarn", 180);
    set_skill("force", 200);
    set_skill("hainmay force", 200);
    set_skill("dodge", 160);
    set_skill("mayin", 180);
    set_skill("parry", 180);
    set_skill("sword", 180);
    set_skill("lunmay", 180);
    map_skill("unarmed", "buddha_zarn");
    map_skill("force", "hainmay force");
    map_skill("dodge", "mayin");
    map_skill("sword", "lunmay");

    set_stat_maximum("gin", 1200);
    set_stat_maximum("kee", 2200);
    set_stat_maximum("sen", 400);
    set_power("S");
    set("attitude", "aggressive");   // 碰面時交給 aggressive_attack()，由自己的節奏出手
    setup();
    foreach( string st, int v in ([ "gin": 1200, "kee": 2200, "sen": 400 ]) ) {
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }

    carry_amount("/obj/money/gold", 40 + random(61));          // 40～100 兩金子
    carry_object("/custom/item/super_skin");                    // 混元一氣袋
    carry_amount("/obj/food/manto", 20 + random(21));           // 饅頭 20～40 個
    carry_amount("/obj/alchemist/minor_heal_pill", 30 + random(21));   // 小還丹 30～50 粒
    carry_amount("/obj/alchemist/major_heal_pill", 2);          // 大還丹 2 粒
    carry_object(weapons[random(sizeof(weapons))]);             // 五把兵器隨機一把，只帶著不用

    call_out("prowl", TICK);
}

// 碰面時（任一方走進房間）由戰鬥程式呼叫。一律傳回 1：不照系統的方式撲上去，
// 改由 prowl() 先做完表情再挑人下殺手。
int aggressive_attack(object ob)
{
    return 1;
}

private int is_prey(object ob, object room)
{
    return objectp(ob) && userp(ob) && interactive(ob)
        && environment(ob) == room
        && ob->query("life_form") != "ghost"
        && !wizardp(ob)                       // 殺人指令不准對巫師下手
        && ob->visible(this_object());        // 看得見才出手
}

private void wander()
{
    delete_temp(T_ROOM);
    delete_temp(T_STEP);
    delete_temp(T_PREY);
    random_move();
}

// 每 1 tick 一次：沒人就走，有人就照順序做表情、下殺手。
void prowl()
{
    object room, prey, *preys;
    int step;

    remove_call_out("prowl");
    call_out("prowl", TICK);

    if( !living(this_object()) || !objectp(room = environment()) ) return;
    if( is_fighting() || is_busy() ) return;   // 一次只打一個，打完再說

    // 禁止打鬥的房間直接走過。
    if( room->query("no_fight") ) {
        wander();
        return;
    }

    preys = filter_array(all_inventory(room), (: is_prey($1, $(room)) :));
    if( !sizeof(preys) ) {
        wander();
        return;
    }

    if( query_temp(T_ROOM) != room ) {
        set_temp(T_ROOM, room);
        set_temp(T_STEP, 0);
        delete_temp(T_PREY);
    }

    step = query_temp(T_STEP);
    switch( step ) {
    case 0:
        command("hmm");
        break;
    case 1:
        command("smirk");
        break;
    case 2:
        prey = preys[random(sizeof(preys))];
        set_temp(T_PREY, prey);
        command("pk " + prey->query("id"));
        break;
    default:
        // pk 對著的那位還在就先打他；打死了（或走了）再隨機挑下一位。
        prey = query_temp(T_PREY);
        if( member_array(prey, preys) < 0 ) prey = preys[random(sizeof(preys))];
        delete_temp(T_PREY);
        command("kill " + prey->query("id"));
        break;
    }
    if( step < 3 ) set_temp(T_STEP, step + 1);
}

// 被殺時由人物系統呼叫：通知客棧大堂三十分鐘後再讓他出現。
void killed_by(object killer, object corpse)
{
    catch(INN->vicch_died());
}
