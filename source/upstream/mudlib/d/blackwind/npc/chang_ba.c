// /d/blackwind/npc/chang_ba.c — 黑風山寨 NPC：黑風寨五頭目 張霸（Chang ba），在山谷中（d/blackwind/valley.c）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（docs/LEGACY_ROOM_NPC_COMPENDIUM.md）。
2026-12-13 使用者指定：強度 S、等級 67、瘋虎刀法與瘋虎功 200、膽識 45、力量 40、根骨 60、
精 1500、氣 2000、會吃三次藥、跟玩家見面就催動瘋虎強盛勢；身上帶唯一的虎紋刀，
虎紋刀還在世上（被別人拿著）時改拿龍紋斬馬刀。被玩家打死時留下遺言後自刎，掉出「張霸的人頭」。
區域文件見 docs/AREA_BLACKWIND.md。
*/
#include <ansi.h>
#include <action.h>
#include "/daemon/misc/heat_b.h"

inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    object blade;

    seteuid(getuid());
    set_name("張霸", ({ "chang ba", "chang", "ba" }));
    set("title", "黑風寨五頭目");
    set_race("human");
    set_class("fighter");
    set_level(67);
    set("gender", "male");
    set("age", 65);
    set("long",
        "張霸乃是黑風寨的五頭目, 原為虎刀門中的好手, 平素行止不端\n"
        ", 於十數年前遭武林正道圍攻後消聲匿跡, 數個月後重現師門,\n"
        "盜走師門寶刀「虎紋刀」後投入黑風寨中, 目前是黑風寨的刀術\n"
        "教頭, 他仗恃著一手爐火純青的瘋虎刀法已是一流高手, 如今寶\n"
        "刀在手更如虎添翼, 近年來不少高手魂飛虎紋刀下, 在武林中已\n"
        "是惡名昭彰, 他正滿臉邪氣惡狠狠地盯著你。\n");
    set("custom_faction", "fighter.tiger");   // 虎刀門（docs/martial_arts/門派武功對照表.md）
    set("legacy_aggressive", 1);   // 2026-12-13 使用者指示：張霸是土匪，見到房間裡的玩家都會出手
    set_attr("cor", 45);
    set_attr("str", 40);
    set_attr("con", 60);   // 根骨 60
    set_skill("tiger-blade", 200);
    set_skill("tiger force", 200);
    map_skill("twohanded blade", "tiger-blade");
    map_skill("force", "tiger force");
    set_stat_maximum("gin", 1500);
    set_stat_maximum("kee", 2000);
    set_power("S");
    setup();
    set_recovery(3);   // 吃三次藥（共用機制，見 std/char/npc.c）
    foreach( string st, int v in ([ "gin": 1500, "kee": 2000 ]) ) {
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }
    // 虎紋刀是唯一的一把；被玩家打走（還在世上）時，張霸重生就改拿龍紋斬馬刀。
    blade = carry_object("/custom/weapon/blade/tiger_blade");   // 虎紋刀
    if( !objectp(blade) || environment(blade) != this_object() )
        blade = carry_object("/custom/weapon/blade/reckless_blade");   // 龍紋斬馬刀
    if( objectp(blade) ) blade->wield();
    carry_object("/custom/armor/armor/shoulder_armor")->wear();   // 藍鋼肩甲
    carry_object("/d/snowkeep/npc/obj/skin_gloves")->wear();   // 鹿皮手套
    carry_object("/custom/armor/cloth/yellow_suit")->wear();   // 黃短衫
    carry_object("/custom/weapon/sword/daoist_sword");   // 指南劍（2026-12-13 使用者指示：身上帶著，不裝備）
}

// 跟玩家見面就催動瘋虎強盛勢。
void init()
{
    object ob = this_player();

    ::init();
    if( objectp(ob) && userp(ob) && living(this_object()) && visible(ob)
    &&  !query_temp("tiger_force/powerup") )
        exert_function("powerup");
}

// 被玩家打死：先留遺言，再橫刀自刎（取代一般的死亡訊息），屍體旁掉出張霸的人頭。
// 其餘步驟與 std/char.c 的 die() 相同，只是不呼叫 COMBAT_D->announce(, "dead")。
// 找出打倒張霸的玩家。最後一下傷害常是昏迷後自己扣的體力，
// 那時 last_damage_giver() 會是張霸自己，所以再看耗盡精氣的人與正在交手的人。
private object find_player_killer()
{
    object env = environment(), *cands = ({ last_damage_giver() });

    if( mapp(query_exhausted()) ) cands += values(query_exhausted());
    if( mapp(query_destroyed()) ) cands += values(query_destroyed());
    if( arrayp(query_enemy()) ) cands += query_enemy();
    foreach( mixed ob in cands )
        if( objectp(ob) && userp(ob) && environment(ob) == env ) return ob;
    return 0;
}

void die()
{
    object env = environment(), killer;

    if( query_temp("blackwind/dying") ) return;   // 遺言說完前不重複處理
    killer = find_player_killer();
    if( !objectp(env) || !objectp(killer) || !userp(killer) ) {
        ::die();
        return;
    }

    if( find_object(HEAT_D) ) HEAT_D->on_death(this_object());
    remove_all_killer();
    guard_ob(0);
    charge_ob(0);
    dismiss_team();
    if( is_busy() ) interrupt(this_object(), INTR_DEATH);
    clear_condition();
    if( !living(this_object()) ) revive(1);

    set_temp("blackwind/dying", 1);
    start_busy(10);
    // 2026-12-13 使用者指示：遺言整句一行不換行，停 1 tick（2 秒）才自刎。
    message_vision(CYN "$N說道﹕想我張霸縱橫一世﹐竟栽在你這毛頭小子手上﹐這顆人頭就拿去吧﹗\n" NOR, this_object(), 0, 1);   // 最後的 1：整句一行不換行
    call_out("finish_death", 2, killer);
}

void finish_death(object killer)
{
    object env = environment(), corpse, head;

    if( !objectp(env) ) {
        destruct(this_object());
        return;
    }
    message_vision(HIR "\n$N把刀一橫﹐往自己脖子上一抹﹐鮮血噴濺﹐頹然倒地。\n\n" NOR, this_object());

    if( objectp(corpse = CHAR_D->make_corpse(this_object(), killer)) )
        corpse->move(env);
    head = new("/d/blackwind/npc/obj/chang_ba_head");
    if( objectp(head) ) head->move(env);
    destruct(this_object());
}
