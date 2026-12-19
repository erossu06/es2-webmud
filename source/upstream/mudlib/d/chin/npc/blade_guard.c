// /d/chin/npc/blade_guard.c — 青邪宮 NPC：青邪帶刀衛（Blade guard），在青邪宮地面巡邏。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/d/chin/npc/chin_base";   // 青邪衛士共用基底：殺了會被青邪尋仇

/* 巡邏：只走青邪宮地面的房間（不下地底、不進草原），見 docs/AREA_CHIN.md。
 * 走到有引水竹的上山小路（P44）就不再往 southdown 下到山洞前廣場（使用者指示，2026-12-19）。 */
#define BLOCKED_ROOM "/d/chin/p44"
#define BLOCKED_DIR  "southdown"

void patrol()
{
    object env, room;
    mapping exits;
    string *dirs = ({});

    call_out("patrol", 4);
    if( !living(this_object()) || is_fighting() || is_busy() ) return;
    if( !objectp(env = environment()) || random(100) >= 10 ) return;
    if( !mapp(exits = env->query("exits")) ) return;
    foreach( string dir, mixed dest in exits ) {
        if( !stringp(dest) || strsrch(dest, "/d/chin/") != 0 ) continue;
        if( base_name(env) == BLOCKED_ROOM && dir == BLOCKED_DIR ) continue;   // 飲水竹那格不往下走
        if( !objectp(room = find_object(dest)) && catch(room = load_object(dest)) ) continue;
        if( objectp(room) && room->query("map/area") == "青邪宮" && !room->query("map/layer")
        &&  room->query("short") != "草原" && room->query("short") != "草原入口" )
            dirs += ({ dir });
    }
    if( sizeof(dirs) )
        "/cmds/std/go"->main(this_object(), dirs[random(sizeof(dirs))]);
}

void create()
{
    seteuid(getuid());
    set_name("青邪帶刀衛", ({ "blade guard", "guard" }));
    set_race("yenhold");
    set_class("fighter");
    set_level(20);
    set("gender", "male");
    set("age", 21);
    set("long", "一名腰懸大刀的青邪宮護衛，穿著一身粗布衣，在宮裡宮外來回巡邏，腳步不疾不徐，眼角卻從不放過任何可疑的動靜。\n");
    set("custom_faction", "fighter.huge");
    set("legacy_patrol", 1);   // 巡邏（patrol() 改成只走地面）
    set_power("B");
    setup();
    carry_object("/obj/area/obj/weirblade")->wield();   // 大刀
    carry_object("/obj/area/obj/cloth")->wear();   // 布衣
}
