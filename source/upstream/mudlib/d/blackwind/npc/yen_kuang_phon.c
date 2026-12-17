// /d/blackwind/npc/yen_kuang_phon.c — 黑風山寨 NPC：黑風寨四頭目 閻狂風（Yen kuang phon），在黑風寨大廳。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。
2026-12-13 使用者指示：等級 60、強度 A、精與氣比同級 A 級多 500。
2026-12-13 放進黑風寨大廳（d/blackwind/great_hall.c）；動手時照舊站紀錄喊一句。區域文件見 docs/AREA_BLACKWIND.md。
舊站區域：黑風寨；房間：黑風寨大廳。
*/
inherit "/custom/legacy_npc/legacy_npc";
inherit "/feature/npc/outlaw.c";   // 土匪檔：殺死的軍人得到戰場功勳

void create()
{
    seteuid(getuid());
    set_name("閻狂風", ({ "yen kuang phon", "yen", "phon" }));
    set("title", "黑風寨四頭目");
    set_race("yaksa");
    set_class("fighter");
    set_level(60);   // 2026-12-13 使用者指示：等級 60、強度 A、精氣各加 500
    set("gender", "male");
    set("age", 75);
    set("long",
        "閻狂風乃是黑風寨的四頭目, 早年拜於封山門下, 但不滿其於\n"
        "封山派之內不受到重視與重用, 故而積怨心中, 也因此他的封山\n"
        "劍招夾帶著一股邪惡之氣, 在幾十年前的一場封山派所舉行的武\n"
        "功比試大會中, 由於出手毫不留情, 殺死其同門師兄, 而因此被\n"
        "逐出師門, 但因為其天資聰穎早已習得封山武功精髓, 加上長年\n"
        "自行修練, 已經到了爐火純青的地步。\n");
    set("custom_faction", "fighter.fonxan");   // 封山派（docs/martial_arts/門派武功對照表.md）
    set("attitude", "aggressive");   // 看到玩家就下殺手
    set_power("A");
    setup();
    foreach( string st in ({ "gin", "kee" }) ) {
        int v = query_stat_maximum(st) + 500;
        set_stat_maximum(st, v);
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }
    carry_object("/custom/weapon/sword/smashing_sword")->wield();   // 巨劍『破石』
    carry_object("/custom/armor/armor/armor_of_violet_rohan")->wear();   // 紫羅點翠戰甲
    carry_object("/custom/armor/cloth/sky_earth_cloth")->wear();   // 天地雲衫
}

// 看到玩家就下殺手（attitude "aggressive"，由戰鬥程式出手），動手時照舊站紀錄喊一句。
// 戰鬥程式出手時會呼叫 kill_ob()，所以在這裡判斷「剛開始跟這位玩家動手」。
void kill_ob(object ob)
{
    int fighting = objectp(ob) && is_fighting(ob);

    ::kill_ob(ob);
    if( !fighting && objectp(ob) && userp(ob) && is_fighting(ob) )
        command("say 臭小子﹗讓你見識俺爐火純青的劍法吧﹗哈哈哈...");
}
