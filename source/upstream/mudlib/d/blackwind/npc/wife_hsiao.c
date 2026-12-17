// /d/blackwind/npc/wife_hsiao.c — 黑風山寨 NPC：蕭夫人，武術教頭蕭秋山的妻子。
// 2026-12-14 使用者指示：住武器室樓上的閣樓（d/blackwind/attic.c），盜賊、等級 30、強度 B，
// 不主動攻擊，戰場功勳 50；穿翠玉髮簪、淡紅女衫，雙手各拿一把蝴蝶短刺（三件都不是唯一物品）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳

void create()
{
    seteuid(getuid());
    set_name("蕭夫人", ({ "wife hsiao", "wife", "hsiao" }));
    set_race("human");
    set_class("thief");
    set_level(30);
    set("gender", "female");
    set("age", 32);
    set("long", @LONG
一個眉目冷豔的婦人，鬢邊斜插一支翠玉髮簪，腰間交叉掛著兩柄短刺。她嘴角總噙著一絲似笑非笑的神情，眼神卻冷得像刀鋒，寨裡的漢子背地裡都說，教頭夫人下手比教頭還狠。
LONG
    );
    set_power("B");
    set("attitude", "peaceful");   // 不主動攻擊（土匪檔預設主動攻擊，使用者指示 2026-12-17）
    setup();
    carry_object("/custom/armor/head/jade_hairpin")->wear();   // 翠玉髮簪
    carry_object("/d/wutang/npc/obj/pink_dress")->wear();   // 淡紅女衫
    carry_object("/d/mengjia/npc/obj/butterfly_stiletto")->wield();   // 蝴蝶短刺（右手）
    carry_object("/d/mengjia/npc/obj/butterfly_stiletto")->wield("secondhand dagger");   // 蝴蝶短刺（左手）
}
