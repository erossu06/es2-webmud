// /d/chin/npc/obj/tiger_heart.c — 虎心：青邪宮狻猊破蠡身上帶著的心臟（使用者，2026-12-13）。

inherit ITEM;

void create()
{
    set_name("虎心", ({ "tiger heart", "heart" }));
    set_weight(800);
    if( !clonep() ) {
        set("unit", "顆");
        set("value", 100);
        set("long", "一顆比拳頭還大上一圈的虎心，暗紅的肉上還帶著幾分餘溫，血水沿著斷口一滴一滴淌下，腥氣直衝鼻端。\n");
    }
    setup();
}
