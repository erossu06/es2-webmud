// /d/blackwind/npc/wang_pin.c — 黑風山寨 NPC：老廚子 王品（Old cook），在山寨伙房賣吃食與燒刀子。
// 2026-12-14 使用者指示：廚藝高超，新做兩道菜與一種酒，另賣饅頭與牛肉包子；不主動攻擊，戰場功勳 250。
// 販賣寫法照 d/wuwei/npc/waiter.c。區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>
inherit F_VILLAGER;
inherit F_VENDOR;
inherit F_BANDIT;   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳

void init()
{
    ::init();
    add_action("do_vendor_list", "list");
}

void create()
{
    seteuid(getuid());
    set_name("王品", ({ "old cook", "cook", "wang pin", "wang" }));
    set("title", "老廚子");
    set_race("human");
    set_class("commoner");
    set_level(30);
    set("gender", "male");
    set("age", 62);
    set("long", @LONG
一個頭髮花白的老廚子，圍裙上油漬斑斑，一雙手卻乾乾淨淨。據說他當年在京城大酒樓掌過勺，不知怎地落草到這山寨裡，寨中上下對他的手藝無不服氣。
LONG
    );
    // merchandise 的數字是庫存份數，價錢是各物品自己的 value。
    set("merchandise", ([
        "/d/blackwind/npc/obj/boar_stew" : 30,
        "/d/blackwind/npc/obj/lotus_chicken" : 30,
        "/d/blackwind/npc/obj/shaodaozi" : 30,
        "/obj/food/manto" : 50,
        "/obj/food/dumpling" : 50,
    ]));
    set_power("B");
    set("attitude", "peaceful");   // 不主動攻擊（土匪檔預設主動攻擊，使用者指示 2026-12-17）
    setup();
    carry_object("/d/npc/obj/coarse_cloth")->wear();   // 粗布衣
}
