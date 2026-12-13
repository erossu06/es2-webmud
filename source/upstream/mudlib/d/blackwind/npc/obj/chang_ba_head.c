// /d/blackwind/npc/obj/chang_ba_head.c — 張霸的人頭：張霸被玩家打死時留下（使用者指示，2026-12-13）。
// 區域文件見 docs/AREA_BLACKWIND.md。

#include <ansi.h>

inherit ITEM;

void create()
{
    set_name(HIR "張霸的人頭" NOR, ({ "head of chang ba", "head" }));
    set_weight(4000);
    if( clonep() )
        set_default_object(__FILE__);
    else {
        set("unit", "顆");
        set("long", "黑風寨五頭目張霸的首級﹐雙眼圓睜﹐臉上猶帶著幾分不甘。\n");
        set("value", 1);
    }
}

// 張霸自刎：遺言說完停 1 tick（2 秒），再顯示自刎訊息，把屍體與人頭放進房間（見 npc/chang_ba.c 的 die()）。
void reveal_later(object env, object corpse)
{
    if( objectp(corpse) ) {
        set_max_encumbrance(corpse->weight() + 1);   // 暫時收著屍體，房間裡先看不到
        if( !corpse->move(this_object()) ) corpse = 0;   // 收不下就讓屍體留在原地
    }
    set_temp("corpse", corpse);
    call_out("reveal", 2, env);
}

void reveal(object env)
{
    object corpse = query_temp("corpse");

    if( !objectp(env) ) {
        if( objectp(corpse) ) destruct(corpse);
        destruct(this_object());
        return;
    }
    message("vision", HIR "\n張霸把刀一橫﹐往自己脖子上一抹﹐鮮血噴濺﹐頹然倒地。\n\n" NOR, env);
    if( objectp(corpse) && environment(corpse) == this_object() ) corpse->move(env);
    set_max_encumbrance(0);
    move(env);
}
