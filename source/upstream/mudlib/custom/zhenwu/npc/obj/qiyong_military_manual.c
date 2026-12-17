// 【杞庸兵書】— 米沛隨身帶的兵書（使用者指定，2026-12-04）。
// 閱讀條件：讀書 60、戰術兵法 60；讀到讀書 125、戰術兵法 125 為止。
// 擺放：NPC 經手的物品，放 custom/zhenwu/npc/obj/（docs/NPC_ITEM_PLACEMENT.md）。
#include <ansi.h>

inherit ITEM;
inherit F_STUDY;

void create()
{
    set_name("【杞庸兵書】", ({ "military manual", "war manual", "manual", "book" }));
    set_weight(1000);
    set("unit", "本");
    set("value", 200);
    set("long",
        "相傳是杞庸留下的行軍手札﹐記載列陣、紮營、進退與糧道調度的心得﹐\n"
        "文字樸實無華﹐書頁邊上滿是歷代軍人的批註與汗漬。\n");
    set("required/skill", ([ "literate": 60, "strategy": 60 ]));
    set("content", ([ "literate": 125, "strategy": 125 ]));
    setup();
}
