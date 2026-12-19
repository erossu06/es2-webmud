// lao_chung.c — 老鍾：武威軍營伙房的伙頭軍，任務三（糧倉失火）嫌疑人之一。
// 穿軟底布靴，沒有鐵釘，可以排除；順口提到有個兵常來討熱水，靴底走起路來喀喀響。
#include <npc.h>
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit F_VILLAGER;
inherit F_SOLDIER;   // 官兵：被殺時求援、同伴互助、官府記仇標記（2026-12-17）

void create()
{
    seteuid(getuid());
    set_name("老鍾", ({ "lao chung", "lao", "chung" }));
    set("title", "伙頭軍");
    set_race("human");
    set_class("soldier");
    set_level(20);
    set("gender", "male");
    set("age", 46);
    set("long", "老鍾是武威軍營伙房的伙頭軍，腰間扎著一條油膩膩的布帶，一雙大手在鍋碗瓢盆間翻飛。\n");
    set_power("C");
    setup();
    carry_object("/d/npc/obj/coarse_cloth")->wear();
    carry_object("/d/npc/obj/clothboot")->wear();
    carry_object("/obj/area/obj/knife")->wield();
}

int accept_fight() { return 0; }

// 村民檔與官兵檔都有 accept_kill()，明確指定用官兵版本（被殺時求援、同伴互助），避免編譯警告。
void accept_kill(object ob) { soldier::accept_kill(ob); }

void accept_inquiry(object who, string key)
{
    if( member_array(key, ({ "糧倉", "縱火", "內奸", "奸細", "火摺子", "鞋印" })) == -1 ) {
        command("say 俺只管灶頭，要吃什麼找店裡的人。");
        return;
    }
    command("say 俺只管灶頭，哪有閒工夫去燒糧倉。");
    command("say 倒是常有個兵來討熱水，一走路靴底就喀喀地響。");
    if( who->query(GS_STAGE) >= 2 ) who->set("wuwei/granary/cook", 1);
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
