// /d/qiaoyin/npc/tu_yeng.c — 喬陰縣 NPC：杜言（依使用者設計表，2026-10-16）。
// 2026-12-13 使用者指示：暱稱「三畏先生」，敘述與年紀改成東大街寫的羿北名士（等級、武功不動）。

#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("杜言", ({ "tu yeng", "tu", "yeng" }));
    set("nickname", "三畏先生");
    set_race("human");
    set_class("fighter");
    set_level(15);
    set("gender", "male");
    set("age", 58);
    set("long", @LONG
一位年近花甲的文士﹐鬚髮半白﹐一襲青布長衫洗得有些發舊﹐神情卻溫潤從容。他是羿北一帶的名士﹐在城裡的天水齋授課多年﹐喬陰百姓提起他無不肅然起敬。只是看他步履沉穩、目光內斂﹐似乎又不只是個讀書人。
LONG
    );
    set_power("C");
    setup();
    carry_object("/d/npc/obj/blood_stained_cloth")->wear();
    carry_object("/obj/area/obj/longsword")->wield();
}
