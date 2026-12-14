// /d/swaylan/npc/gate_guard.c — 水嵐縣 NPC：城門守衛（依水嵐縣設計表）。不攔人。

#include <npc.h>
inherit F_SOLDIER;

// 出生時隨機拿其中一種兵器（設計表）。
string *weapons = ({
    "/obj/area/obj/pike",
    "/obj/area/obj/weirblade",
    "/obj/area/obj/broadsword",
    "/d/swaylan/npc/obj/huge_axe",
});

void create()
{
    object weapon;

    seteuid(getuid());
    set_name("城門守衛", ({ "guard" }));
    set_race("human");
    set_class("soldier");
    set_level(20);
    set("age", 25);
    set("long", @LONG
一名身披鐵甲的官兵，手執兵器守在城門邊，兩眼不住地打量著進出的行人，神情一絲不苟。
LONG
    );
    set_skill("unarmed", 40);
    set_skill("dodge", 40);
    set_skill("parry", 40);
    set_skill("twohanded pike", 40);
    set_skill("blade", 40);
    set_skill("sword", 40);
    set_skill("twohanded axe", 40);
    // 狂擊亂鬥提高到 200（使用者指示，2026-11-10）。手動設定後系統不會自動加施展動作，
    // 所以自己加上：戰鬥中 30% 機率施展（同 std/char/npc.c 的預設）。
    set_skill("berserk", 200);
    set("chat_chance_combat", 30);
    set("chat_msg_combat", ({ (: command, "berserk" :) }));
    set_power("A");
    setup();
    // 長槍照守衛會的雙握槍法裝備；其他兵器照預設握法（武器預設改為先單握，2026-12-15）。
    weapon = carry_object(weapons[random(sizeof(weapons))]);
    if( !weapon->wield("twohanded pike") ) weapon->wield();
    carry_object("/d/swaylan/npc/obj/ring_mail")->wear();
    carry_object("/d/npc/obj/clothboot")->wear();
}
