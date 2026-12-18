// /d/fengcheng/npc/si_ma_wei.c — 舊站 NPC：司馬蔚（Si-ma wei）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。舊站區域：風城；房間：/d/fengcheng/tower。
兵器：碎腦鎚（使用者指示，2026-12-18；舊站的太陽巨神劍尚未製作）。
*/
inherit "/custom/legacy_npc/legacy_soldier";   // 舊站 NPC＋官兵檔：被殺時求援、同伴互助、官府記仇標記（2026-12-17）

void create()
{
    seteuid(getuid());
    set_name("司馬蔚", ({ "si-ma wei", "si-ma", "wei" }));
    set("title", "風城大將軍");
    set_race("human");
    set_class("soldier");
    set_level(55);
    set("gender", "male");
    set("age", 25);
    set("long",
        "風城的大將軍。聽人說他兩年前還只是個小卒，也沒有什麼戰功，不知\n"
        "為什麼會被提升為大將軍。\n");
    set_power("A");
    setup();
    carry_object("/d/npc/obj/ring_of_mighty_lord")->wear();   // 霸王指環
    carry_object("/d/npc/obj/steel_armor")->wear();   // 精鋼戰甲
    carry_object("/custom/weapon/blunt/crasher_maul")->wield("twohanded blunt");   // 碎腦鎚（使用者指示，2026-12-18）
}

// 繼承官兵檔但不主動追殺有官府記號的人（使用者指示，2026-12-17）。
void init()
{
    mixed mark = query("vendetta_mark");

    // 不追殺殺過官兵的人（使用者指示，2026-12-17）：系統在見面時（init）依記仇標記出手，
    // 這段期間暫時拿掉標記；標記本身保留，被殺時兇手照樣會被記仇。
    delete("vendetta_mark");
    ::init();
    set("vendetta_mark", mark);
}
