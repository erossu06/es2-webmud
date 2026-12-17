// /d/chin/npc/obj/ox_tendon.c — 老牛筋（Tendon），踏天神牛（R14 爛泥塘）擊殺後留下。
// 女兒村匕法解謎用來綁小金鼠（d/chin/npc/golden_rat.c），綁好後交給語小梅（使用者同意，2026-12-17）。

inherit ITEM;

void create()
{
    set_name("老牛筋", ({ "tendon" }));
    set_weight(300);
    if( !clonep() ) {
        set("unit", "條");
        set("value", 100);
        set("long", "一條從老牛腿上抽出來的牛筋，又粗又韌，用力拉扯也紋絲不斷。\n");
    }
    setup();
}
