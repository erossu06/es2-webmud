// /d/chin/npc/chin_chao_tian.c — 舊站 NPC：秦朝天（Chin chao tian）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。放在青邪宮（d/chin）。
舊站區域：未能判定；房間：—。
劉愾之的信任務串（使用者，2026-12-14）：站在 V48 泥土路，對著驛馬車叫囂，不主動攻擊；
身上是普通的板斧（/obj/area/obj/broadaxe）；被劉尚民託付過的人（暫存記號 chin/shangmin_asked）打死他，
才取出染血的板斧（/d/chin/npc/obj/broadaxe），普通板斧刪掉（使用者，2026-12-15）。
設計：docs/martial_arts/共通_行雲舞天腳.md。
*/
inherit "/custom/legacy_npc/legacy_npc";

#define SHOUT 6    // 3 tick 叫囂一次（使用者，2026-12-15）
#define AXE        "/obj/area/obj/broadaxe"
#define BLOODY_AXE "/d/chin/npc/obj/broadaxe"
#define ASKED      "chin/shangmin_asked"
#define GREET 2    // 有人進來，過 1 tick 先喊一句

void init()
{
    ::init();
    if( userp(this_player()) ) {
        remove_call_out("greet");
        call_out("greet", GREET);
    }
}

private int has_player()
{
    object env = environment();
    return env && sizeof(filter_array(all_inventory(env), (: userp :)));
}

private void say_line(int i)
{
    switch( i ) {
    case 0: command("say 別再躲著了！快出來！"); break;
    case 1: command("say 別以為躲在車子中就沒事，我的人很快就到了。"); break;
    case 2: command("say 就你們兩個手無縛雞之力的人，別再躲了。"); break;
    }
}

/* 有人進來：先喊一句（三句之一，一定開口），之後每 3 tick 照常隨機。 */
void greet()
{
    if( !has_player() ) return;
    if( living(this_object()) && !is_fighting() ) say_line(random(3));
    remove_call_out("shout");
    call_out("shout", SHOUT);
}

/* 每 3 tick 隨機一種：三句叫囂或不說話；房間裡沒有玩家就停。 */
void shout()
{
    if( !has_player() ) return;
    if( living(this_object()) && !is_fighting() ) say_line(random(4));
    call_out("shout", SHOUT);
}

/* 打死他的人在場、且被劉尚民託付過，才取出染血的板斧；身上的普通板斧刪掉，屍體裡就沒有。
   沒被託付過的人打死，屍體裡只有普通的板斧（使用者，2026-12-15）。 */
private object find_player_killer()
{
    object env = environment(), *cands = ({ last_damage_giver() });

    if( arrayp(query_enemy()) ) cands += query_enemy();
    foreach( mixed ob in cands )
        if( objectp(ob) && userp(ob) && environment(ob) == env ) return ob;
    return 0;
}

void die()
{
    object killer = find_player_killer(), axe;
    string who = name();

    // 先換掉斧頭：普通板斧刪掉，染血的板斧先做好放在一旁（不進屍體）。
    if( objectp(killer) && killer->query_temp(ASKED) ) {
        foreach( object ob in all_inventory(this_object()) )
            if( base_name(ob) == AXE ) destruct(ob);
        axe = new(BLOODY_AXE);
    }
    ::die();
    // 確定死了（屍體出現、「死了」的敘述之後）才交給打死他的人。
    if( !objectp(axe) ) return;
    if( !objectp(killer) ) { destruct(axe); return; }
    tell_object(killer, "你從" + who + "的身上取出沾血的板斧。\n");
    if( !axe->move(killer) ) axe->move(environment(killer));
    killer->delete_temp(ASKED);
}

void create()
{
    seteuid(getuid());
    set_name("秦朝天", ({ "chin chao tian", "chin", "tian", "chao" }));
    set_race("human");
    set_class("fighter");
    set_level(20);
    set("gender", "male");
    set("age", 45);
    set("long",
        "一身草繩繫綁厚皮裘衣的高瘦大漢﹐由他一臉瘡疤褐黃的麻子臉看來﹐\n"
        "此人約莫四十來歲。\n");
    // 擊殺者獲得戰場功勳（使用者，2026-12-15）。
    set("bounty", ([ "military service": 150 ]));
    set_power("B");
    setup();
    carry_object("/d/baihua/npc/obj/straw_boots")->wear();   // 草鞋
    carry_object("/obj/area/obj/robe")->wear();   // 布袍
    carry_object("/obj/armor/fur_hat")->wear();   // 毛皮帽
    carry_object(AXE)->wield();   // 板斧（普通的，會擲詞綴）
}
