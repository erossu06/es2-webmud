// /d/goat/npc/li_fong_hwa.c — 舊站 NPC：利丰華（Lee fong-hwa）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。
舊站區域：隱教；房間：練武場。2026-12-16 放進野羊山練武場（/d/goat/yard，docs/AREA_GOAT.md）。
隱教師父（使用者定案，2026-12-16，docs/martial_arts/隱教_門派設計.md）：
- 拜師信物是瞎眼老太婆給的古錢（d/snow/npc/obj/coin.c）；交古錢、承認是老人家給的，才能拜師。
- 只收沒有門派的盜賊；拜師後成為「隱教弟子」。
- 傳授小孚遊功、鷹爪功、移形換影，人物等級 5 起另教基本內功（玩家自己 acquire，拜師不自動給）。
- 在練武場與峭壁之間潛行走動，警覺性不夠的人看不見她。
- 戰鬥中施展無影千重（exert fade shadow）與搏空之勢（perform eagle claw:soar）；不會快速背刺。
*/
#include <ansi.h>

inherit "/custom/legacy_npc/legacy_npc";

#define FACTION         "thief.yin"
#define TOKEN_MARK      "yin/token"        // 玩家身上的記號：已經憑古錢得到利丰華認可
#define ASKING          "yin/asking"       // 利丰華暫存：正在跟誰談古錢的事
#define TICK            2                  // 一回合兩秒
#define WANDER_INTERVAL 4
#define WANDER_CHANCE   10

// 只在練武場與峭壁之間潛行走動（使用者定案，2026-12-16）。
private string *rooms = ({ "/d/goat/yard", "/d/goat/cliff_top" });

private string *advice = ({
    "她老人家看人從沒走過眼﹐既然肯把錢交給你﹐我便信你一回。",
    "我這回有要事在外﹐一切只能從簡﹐日後有機會﹐記得到教裡來瞧瞧。",
    "教裡規矩不多﹐只有一條﹕同門的事﹐爛在肚子裡也不許往外說。",
    "想清楚了﹐就來拜師吧。",
});

void hide();

void create()
{
    seteuid(getuid());
    set_name("利丰華", ({ "li fong-hwa", "li", "fong-hwa", "fong", "hwa" }));
    set("title", "隱教聖女");
    set_race("ashura");
    set_class("thief");
    set_level(50);
    set("gender", "female");
    set("age", 25);
    set("long",
        "一個容色十分美艷的女子，身形婀娜，臉上帶著淺淺的微笑。\n");
    set("custom_faction", FACTION);   // 隱教（docs/martial_arts/門派武功對照表.md）
    set_skill("force", 160);
    set_skill("dodge", 160);
    set_skill("unarmed", 160);
    set_skill("lightswift", 160);
    set_skill("shadow shift", 160);
    set_skill("eagle claw", 160);
    set_skill("sneak", 100);
    map_skill("force", "shadow shift");
    map_skill("dodge", "shadow shift");
    map_skill("unarmed", "eagle claw");
    set_power("A");
    setup();
    carry_object("/d/npc/obj/silk_cloth")->wear();   // 天蠶寶衣
    carry_object("/d/swaylan/lunmay/npc/obj/silver_girth")->wear();   // 銀彎束腰
    carry_object("/custom/armor/hand/silk_gloves")->wear();   // 蠶絲手套
    carry_object("/custom/armor/armor/white_dragon_plate")->wear();   // 混天白龍
    carry_object("/d/swaylan/lunmay/npc/obj/white_ring")->wear();   // 白玉戒指
    if( clonep() ) {
        hide();
        call_out("wander", WANDER_INTERVAL);
    }
}

// ------------------------------------------------------------------
// 潛行：藏身程度 30～119，比玩家的警覺性高就看不見她。戰鬥中現身。
// ------------------------------------------------------------------

void hide()
{
    set_temp("pending/hidden", 30 + random(90));
}

void wander()
{
    object env;
    string dest;

    call_out("wander", WANDER_INTERVAL);
    if( !living(this_object()) || is_fighting() || is_busy() || query_temp(ASKING) ) return;
    if( !objectp(env = environment()) || random(100) >= WANDER_CHANCE ) return;
    dest = base_name(env) == rooms[0] ? rooms[1] : rooms[0];
    if( member_array(base_name(env), rooms) == -1 ) return;
    if( move(dest) ) hide();
}

static void heart_beat()
{
    ::heart_beat();
    if( !this_object() || !living(this_object()) || !is_fighting() ) return;
    if( query_temp("pending/hidden") ) delete_temp("pending/hidden");
    if( is_busy() ) return;
    if( !query_temp("shadow_shift/fade") )
        exert_function("fade shadow");
    else if( !query_temp("eagle_claw/soar") )
        perform_action("eagle claw", "soar");
}

// ------------------------------------------------------------------
// 信物：瞎眼老太婆給的古錢（使用者定案，2026-12-16）。
// 1. emote 接過古錢  2. 問是不是老人家給的  3. 玩家說是或點頭
// 4. emote 輕笑  5～8. 交代幾句（第 5 句起可以拜師）。每句隔 1 tick。
// ------------------------------------------------------------------

private int still_here(object who)
{
    return objectp(who) && environment(who) == environment();
}

void take_coin(object who)
{
    if( !still_here(who) ) { delete_temp(ASKING); return; }
    command("emote 接過古錢﹐指尖在錢面上輕輕一抹﹐臉上的笑意淡了幾分。");
    call_out("ask_token", TICK, who);
}

void ask_token(object who)
{
    if( !still_here(who) ) { delete_temp(ASKING); return; }
    command("say 這枚錢﹐是那位瞎了眼的老人家給你的﹖");
    set_temp(ASKING, who);
    call_out("give_up", 60, who);   // 一直不回答就不等了，古錢已經收走
}

void give_up(object who)
{
    if( query_temp(ASKING) == who ) delete_temp(ASKING);
}

void say_advice(object who, int i)
{
    if( !still_here(who) || i >= sizeof(advice) ) { delete_temp(ASKING); return; }
    if( i == 0 ) who->set(TOKEN_MARK, 1);
    command("say " + advice[i]);
    if( i + 1 < sizeof(advice) ) call_out("say_advice", TICK, who, i + 1);
    else delete_temp(ASKING);
}

void approve(object who)
{
    if( !still_here(who) ) { delete_temp(ASKING); return; }
    message_vision(CYN "$N掩嘴輕笑﹐眼波在$n身上轉了一圈。\n" NOR, this_object(), who, 1);   // 看的人是自己就顯示「你」
    call_out("say_advice", TICK, who, 0);
}

int accept_object(object who, object ob)
{
    if( !ob->query("thief_token") ) return 0;
    if( query_temp(ASKING) ) return 0;   // 別人正在交古錢：不收，古錢留在玩家身上
    set_temp(ASKING, 1);                 // 問話之前也算忙著，避免兩人同時交古錢
    call_out("take_coin", 1, who);       // 等「你拿出古錢交給利丰華」那行先出現
    call_out("drop_token", 1, ob);
    return 1;
}

void drop_token(object ob)
{
    if( objectp(ob) ) destruct(ob);
}

/* 玩家回答：說「是」「對」「沒錯」「正是」「嗯」之類（不含「不」「沒有」）都算肯定。 */
private int positive(string arg)
{
    if( !stringp(arg) ) return 0;
    if( strsrch(arg, "不") != -1 || strsrch(arg, "沒有") != -1 ) return 0;
    foreach(string w in ({ "是", "對", "沒錯", "正是", "嗯", "恩", "yes", "Yes" }))
        if( strsrch(arg, w) != -1 ) return 1;
    return 0;
}

private void answered(object who)
{
    set_temp(ASKING, 1);   // 交代完之前仍算忙著
    call_out("approve", TICK, who);
}

void relay_say(object who, string arg)
{
    if( query_temp(ASKING) != who ) return;
    if( positive(arg) ) answered(who);
}

void relay_emote(object who, string verb)
{
    if( query_temp(ASKING) != who ) return;
    if( verb == "nod" ) answered(who);
}

// ------------------------------------------------------------------
// 拜師：只收沒有門派、帶過古錢的盜賊；不收的人一律笑笑地望著他（使用者定案，2026-12-16）。
// ------------------------------------------------------------------

int accept_info(object ob, string type)
{
    return type == "skills";
}

int accept_apprentice(object me)
{
    string faction = me->query("custom_faction"), title = me->query("title");

    if( faction == FACTION ) return 1;
    if( me->query_class() != "thief"
    ||  (stringp(faction) && faction != "")
    ||  (stringp(title) && strsrch(title, "瑯夷") != -1)
    ||  !me->query(TOKEN_MARK) ) {
        message_vision(CYN "$N笑吟吟地望著$n﹐一句話也沒說。\n" NOR, this_object(), me, 1);
        return 0;
    }
    return 1;
}

int init_apprentice(object me)
{
    if( ::init_apprentice(me) ) {
        me->set("title", "隱教弟子");
        me->set("custom_faction", FACTION);
        command("say 起來吧﹐從今往後你便是隱教弟子了。");
    }
    return 1;
}

// ------------------------------------------------------------------
// 傳授：隱教弟子才教小孚遊功、鷹爪功、移形換影；學習條件照各武功的 valid_learn()。
// 基本內功（force）人物等級 5 才教（使用者定案，2026-12-16，比照吳長貴）。
// 每門只補足到剛好可以升到 1 級的經驗（比照吳長貴）。
// ------------------------------------------------------------------

int acquire_skill(object me, string skill)
{
    object art;

    if( me->query("custom_faction") != FACTION ) return 0;
    if( member_array(skill, ({ "lightswift", "eagle claw", "shadow shift", "force" })) == -1 ) return 0;
    if( skill == "force" && me->query_level() < 5 )
        return notify_fail("利丰華搖頭道：你的根基尚淺﹐還摸不透內功的門道。\n");
    if( objectp(art = SKILL_D(skill)) && !art->valid_learn(me) ) return 0;

    if( me->query_learn(skill) >= me->skill_threshold(skill, 1) )
        return notify_fail("利丰華笑道：入門的訣竅都教給你了﹐往後自己去琢磨。\n");

    me->improve_skill_exact(skill, me->skill_threshold(skill, 1) - me->query_learn(skill));
    tell_object(me, CYN + "利丰華將「" + to_chinese(skill) + "」的入門訣竅傳授給你。\n" NOR);
    return 1;
}
