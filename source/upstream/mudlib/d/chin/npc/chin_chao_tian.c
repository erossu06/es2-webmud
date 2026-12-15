// /d/chin/npc/chin_chao_tian.c — 舊站 NPC：秦朝天（Chin chao tian）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。放在青邪宮（d/chin）。
舊站區域：未能判定；房間：—。
劉愾之的信任務串（使用者，2026-12-14）：站在 V48 泥土路，對著驛馬車叫囂，不主動攻擊；
改用 /d/chin/npc/obj/broadaxe，死的時候才加上任務記號，打倒後交給劉尚民（偷來的不算）。
設計：docs/martial_arts/共通_行雲舞天腳.md。
*/
inherit "/custom/legacy_npc/legacy_npc";

#define SHOUT 6    // 3 tick 叫囂一次（使用者，2026-12-15）
#define AXE   "/d/chin/npc/obj/broadaxe"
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

/* 死的時候才在身上的板斧加任務記號：被偷走的斧頭沒有記號，劉尚民不收（使用者，2026-12-15）。 */
void die()
{
    foreach( object ob in all_inventory(this_object()) )
        if( base_name(ob) == AXE ) ob->set("chin/kaizhi_axe", 1);
    ::die();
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
    carry_object(AXE)->wield();   // 板斧（任務記號）
}
