// /d/qiaoyin/npc/han_wen_suei.c — 舊站 NPC：韓文緒（Han wen-suei）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。尚未放入地圖。
舊站區域：喬陰縣；房間：—。

互保（使用者指示，2026-11-01；2026-12-17 改為直接繼承官兵檔）：
韓文緒繼承官兵檔（/feature/npc/soldier.c），被 kill 時向同房間求援、收到求援就出手、
切磋一律拒絕，並帶官府記仇標記。官兵檔寫在 legacy_npc 之後，它的 accept_fight、
accept_kill 會蓋過武人母體的版本。用路徑而不是 F_SOLDIER，因為 legacy_npc 已經帶進 npc.h。
*/
inherit "/custom/legacy_npc/legacy_npc";
inherit "/feature/npc/soldier.c";

void create()
{
    seteuid(getuid());
    set_name("韓文緒", ({ "han wen-suei", "han", "wen-suei" }));
    set("title", "喬陰縣督護衛");
    set_race("yenhold");
    set_class("soldier");
    set_level(30);
    set("gender", "male");
    set("age", 35);
    set("long",
        "韓文緒是喬陰縣城的都護衛，負責喬陰縣的軍務工作，他的武藝雖然還\n"
        "稱不上一流高手，但是家傳的韓家槍法倒也已有八九分火候，在江湖上\n"
        "頗有些名頭。\n");
    set_power("B");
    setup();
    carry_object("/d/npc/obj/clothboot")->wear();   // 皂步靴
    carry_object("/d/qiaoyin/npc/obj/cyan_cloth")->wear();   // 青布官服
    carry_object("/d/qiaoyin/npc/obj/thunder_pike")->wield();   // 紫電紅纓槍
    carry_object("/d/qiaoyin/npc/obj/battle_helm")->wear();   // 步軍戰盔
    carry_object("/d/qiaoyin/npc/obj/battle_armor")->wear();   // 步軍戰鎧
    carry_object("/obj/cloth")->wear();   // 布衣
}
