// /d/chin/npc/liu_shang_min.c — 舊站 NPC：劉尚民（Liu shang min）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。放在青邪宮（d/chin）。
舊站區域：未能判定；房間：—。
劉愾之的信任務串（使用者，2026-12-14）：劉愾之之子，守在驛馬車（V46）擋往車廂（V44）的路
（攔人由 V46 的 valid_leave 呼叫 block()）；
說第二句話時給往北的人暫存記號 chin/shangmin_asked（打死秦朝天才拿得到染血的板斧）；
只認染血的板斧（/d/chin/npc/obj/broadaxe），收到就放行（玩家暫存記號 chin/kaizhi_pass，到領信或離線為止）。
設計：docs/martial_arts/共通_行雲舞天腳.md。
*/
inherit "/custom/legacy_npc/legacy_npc";

#define AXE   "/d/chin/npc/obj/broadaxe"
#define PASS  "chin/kaizhi_pass"
#define TIMES "chin/shangmin_blocked"
#define ASKED "chin/shangmin_asked"
#define PAUSE 2   // 停頓 1 tick

void ask_help(object me);

/* 驛馬車（V46）的 valid_leave 往北時來問：要擋就傳回給被擋的人看的那一句，不擋傳回 0。
   第一次說兩句，第二、三次只說第二句，第四次起只攔人、不再開口。 */
string block(object me)
{
    int times;

    if( !userp(me) || me->query_temp(PASS) ) return 0;
    if( !living(this_object()) || is_fighting() ) return 0;
    me->add_temp(TIMES, 1);
    times = me->query_temp(TIMES);
    message("vision", name() + "橫過齊眉棍，將" + me->name() + "攔了下來。\n", environment(), me);
    if( times == 1 ) call_out("first_word", 0, me);
    else if( times <= 3 ) call_out("ask_help", 0, me);
    return name() + "橫過齊眉棍，將你攔了下來。\n";
}

void first_word(object me)
{
    if( !objectp(me) || environment(me) != environment() || !living(this_object()) ) return;
    command("say 父親大人正在休息，請" + me->rank("respectful") + "暫勿打擾。");
    call_out("ask_help", PAUSE, me);
}

void ask_help(object me)
{
    if( !objectp(me) || environment(me) != environment() || !living(this_object()) ) return;
    command("say 如若" + me->rank("respectful") + "真有要事要找父親，先去把前面的無賴幫忙打發走。");
    me->set_temp(ASKED, 1);   // 受託的人打死秦朝天，才取得染血的板斧
}

int accept_object(object who, object ob)
{
    if( base_name(ob) != AXE ) return 0;   // 只認染血的板斧
    call_out("destruct_axe", 0, ob);
    who->set_temp(PASS, 1);
    call_out("let_in", 0, who);   // 等「交給」的敘述出現後再開口
    return 1;
}

void let_in(object who)
{
    if( !objectp(who) || !living(this_object()) ) return;
    command("emote 拱了拱手。");
    command("say 看來" + who->rank("respectful") + "確有要事要找父親，請進……");
}

void destruct_axe(object ob)
{
    if( objectp(ob) ) destruct(ob);
}

void create()
{
    seteuid(getuid());
    set_name("劉尚民", ({ "liu shang min", "liu", "min", "shang min", "shang" }));
    set_race("human");
    set_class("fighter");
    set_level(10);
    set("gender", "male");
    set("age", 20);
    set("long",
        "一位年約二十的魁武青年﹐高顴短髮蓄鬍﹐雙眼圓猙如銅鈴﹐身著黃麻\n"
        "短掛鹿皮靴。手上一根齊眉長棍撈在肩背正不時低聲嘆息著。\n");
    set_power("C");
    setup();
    carry_object("/obj/cloth")->wear();   // 布衣
    carry_object("/d/baihua/npc/obj/straw_boots")->wear();   // 草鞋
    carry_object("/d/lee/npc/obj/brow_staff")->wield();   // 齊眉棍
}
