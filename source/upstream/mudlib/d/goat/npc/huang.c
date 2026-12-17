// /d/goat/npc/huang.c — 舊站 NPC：黃十四娘（Huang）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。
舊站區域：隱教；房間：山洞峭壁前。2026-12-16 放進野羊山（docs/AREA_GOAT.md），
只在山洞峭壁前與兩段小路（/d/goat/cliff、wpath2、wpath1）之間走動，看到玩家就
主動出手（使用者定案）；盜賊（不分門派，含隱教、瑯夷派）不出手（使用者指示，2026-12-17）。
*/
inherit "/custom/legacy_npc/legacy_npc";

#define WANDER_INTERVAL 4      // 每 2 tick 擲一次
#define WANDER_CHANCE   10     // 10% 機率走動

// 只在這三間房間之間走動。
private string *rooms = ({ "/d/goat/cliff", "/d/goat/wpath2", "/d/goat/wpath1" });

void create()
{
    seteuid(getuid());
    set_name("黃十四娘", ({ "huang" }));
    set("title", "隱教殺手");
    set_race("human");
    set_class("thief");
    set_level(40);
    set("gender", "female");
    set("age", 25);
    set("long",
        "一個膚色黝黑的女子，年紀似乎不到三十，但是卻滿頭白髮。\n");
    set("custom_faction", "thief.yin");   // 隱教（docs/martial_arts/門派武功對照表.md）
    set_power("B");
    setup();
    carry_object("/custom/armor/feet/soft_leather_boots")->wear();   // 軟皮靴
    carry_object("/custom/armor/armor/shapeless_heartguard")->wear();   // 無形心鏡
    carry_object("/custom/armor/cloth/black_robe")->wear();   // 黑袍
    // 兩把椎心刺，主手與副手各一（使用者指示，2026-12-17）。
    carry_object("/custom/weapon/dagger/dire_spike")->wield("dagger");              // 椎心刺（主手）
    carry_object("/custom/weapon/dagger/dire_spike")->wield("secondhand dagger");   // 椎心刺（副手）
    carry_object("/custom/armor/neck/dark_necklace")->wear();   // 闇之項鏈
    if( clonep() ) call_out("wander", WANDER_INTERVAL);
}

// 看到玩家就下殺手，同門的隱教弟子例外。
// 見面時（init）先不出手，等玩家看完房間再動手：init() 在玩家移動途中就會被呼叫，
// 那時房間敘述還沒顯示（使用者回報，2026-12-17）。與系統主動攻擊一樣延後一下。
void init()
{
    object ob = this_player();

    ::init();
    if( objectp(ob) && userp(ob) && ob->query_class() != "thief" )
        call_out("attack_on_sight", 1, ob);
}

void attack_on_sight(object ob)
{
    if( !objectp(ob) || !living(this_object()) || is_fighting(ob) ) return;
    if( environment(ob) != environment() || !environment() ) return;
    if( environment()->query("no_fight") || !ob->visible(this_object()) ) return;
    // 先試著偷襲，跟土匪檔一樣（使用者指示，2026-12-17）：條件由偷襲指令自己判斷，
    // 偷襲開始了（進入忙碌）就交給它，不符合條件才直接下殺手。
    if( !is_busy() && !is_fighting() ) {
        command("backstab " + ob->query("id"));
        if( is_busy() || is_fighting(ob) ) return;
    }
    kill_ob(ob);
}

void wander()
{
    object env;
    mapping exits;
    string *dirs = ({});

    call_out("wander", WANDER_INTERVAL);
    if( !living(this_object()) || is_fighting() || is_busy() ) return;
    if( !objectp(env = environment()) || random(100) >= WANDER_CHANCE ) return;
    if( !mapp(exits = env->query("exits")) ) return;
    foreach( string dir, mixed dest in exits )
        if( stringp(dest) && member_array(dest, rooms) != -1 ) dirs += ({ dir });
    if( sizeof(dirs) ) command("go " + dirs[random(sizeof(dirs))]);
}
