// /d/chin/npc/nightmare_tiger.c — 青邪宮 NPC：狻猊 破蠡（Nightmare tiger），草原 F34，在草原裡走動。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>

/* 在草原（青邪宮的「動物園」）裡走動，不離開草原。 */
void roam()
{
    object env, room;
    mapping exits;
    string *dirs = ({});

    call_out("roam", 4);
    if( !living(this_object()) || is_fighting() || is_busy() ) return;
    if( !objectp(env = environment()) || random(100) >= 15 ) return;
    if( !mapp(exits = env->query("exits")) ) return;
    foreach( string dir, mixed dest in exits ) {
        if( !stringp(dest) || strsrch(dest, "/d/chin/") != 0 ) continue;
        if( !objectp(room = find_object(dest)) && catch(room = load_object(dest)) ) continue;
        if( objectp(room) && room->query("short") == "草原" )
            dirs += ({ dir });
    }
    if( sizeof(dirs) )
        "/cmds/std/go"->main(this_object(), dirs[random(sizeof(dirs))]);
}

void setup()
{
    ::setup();
    if( clonep() ) call_out("roam", 4);
}

void create()
{
    seteuid(getuid());
    set_name("破蠡", ({ "nightmare tiger", "tiger" }));
    set("title", "狻猊");
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("unit", "頭");
    set("attitude", "aggressive");   // 看到玩家就下殺手（戰鬥程式處理，見 combatd.c 的 start_aggressive）
    set("long", "一頭身形碩大的斑紋猛虎，額上的王字紋路深得像是刀刻出來的，是青邪山上許多人的惡夢。官府與江湖好手幾番上山討伐都鎩羽而歸，牠的傳說也就越傳越玄。\n");
    set("beast_actions", ({
        ([ "action": "$N一聲咆哮，張開血盆大口往$n的$l咬落", "damage_type": "咬傷" ]),
        ([ "action": "$N揮起巨掌往$n的$l橫掃過去", "damage_type": "抓傷" ]),
        ([ "action": "$N弓身一躍，整個身子往$n的$l撲壓下來", "damage_type": "瘀傷" ]),
    }));
    set("beast_can_wear", 1);   // 野獸種族的例外：讓牠披上破蠡虎皮（daemon/race/beast.c）
    set_beast(8);   // 野獸強度（1～10），數值見 daemon/race/beast.c
    setup();
    carry_object("/d/chin/npc/obj/tiger_armor")->wear();   // 破蠡虎皮
    carry_object("/d/chin/npc/obj/tiger_heart");   // 虎心
}
