// /d/chin/npc/eaname_old_bonze.c — 青邪宮 NPC：二念老僧（Eaname old-bonze），八穴鬼徑第三關氣穴房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
// 慈顏除障手任務「一跪一掌之諾」（使用者定案，2026-12-11，docs/martial_arts/共通_慈顏除障手.md）：
//   三拜（使用者定案，2026-12-11 修訂）：
//   第一拜受他一掌（扣氣 100 - random(慧根)），random(慧根) > 20 才算過，沒過再拜還是第一拜；
//   第二拜再受一掌（不骰）；第三拜不出掌，他改跟隨、保護這位玩家，問要不要聽「普心斷慾咒」；
//   60 秒內說「好」就念經，聽完回復精、氣各 50 + random(慧根)，第一次另外學會慈顏除障手。
//   拜完第三拜的人之後每次都只跑第三拜。每行敘述停 1 tick，敘述跑完前不受跪（這就是冷卻）。
// 跟隨送行（使用者定案，2026-12-13）：跟到太乙觀前庭，跟隨的人往觀門走時，他留話、取消跟隨與保護，回氣穴房。
#include <ansi.h>

inherit "/custom/legacy_npc/legacy_npc";

#define QUEST_SKILL "buddha_zarn"
#define Q_STAGE     "quest/buddha_zarn/stage"   // 玩家：拜完第三拜就是 2（沿用舊值）
#define Q_STEP      "quest/buddha_zarn/step"    // 玩家：1 過了第一拜、2 拜完第二拜
#define BUSY        "buddha_zarn/busy"          // 二念：敘述進行中
#define ASKED       "buddha_zarn/asked"         // 二念：問過要不要聽經的人
#define ASKED_AT    "buddha_zarn/asked_at"      // 二念：問的時間
#define TICK        2                           // 1 tick = 2 秒
#define WAIT_YES    60                          // 等「好」的時限（秒）
#define MIN_KEE     120                         // 目前的氣不到這個數，二念不出掌
#define STAGE2_ROLL 20                          // random(慧根) 大於這個數才算過第一拜

void idle_chat(string cmd);

void create()
{
    seteuid(getuid());
    set_name("二念老僧", ({ "eaname old-bonze", "old-bonze", "bonze" }));
    set("title", "清境寺住持");
    set_race("human");
    set_class("monk");
    set_level(60);
    set("gender", "male");
    set("age", 60);
    set("long", "一位鬚眉皆白的老和尚，盤膝坐在牆下，一手輕敲木魚，口中低誦大悲咒，臉上滿是慈和之色。他是清境寺的住持，不知為何會在這陰森的鬼徑中結廬而居，周身卻不沾半分殺氣。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: idle_chat, "say 這位施主﹐前面就是萬惡源﹐就此停步吧……" :),
        (: idle_chat, "emote 拂了拂衣袖﹐嘆了口氣﹐眼中愁絲滿布﹐似乎有無限的煩惱……" :),
        (: idle_chat, "emote 沉聲吟誦著﹕無罣礙故﹐無有恐怖﹐遠離顛倒夢想……" :),
    }));
    set_power("S");
    set_skill("unarmed", 120);
    set_skill(QUEST_SKILL, 120);
    map_skill("unarmed", QUEST_SKILL);
    setup();
    carry_object("/obj/area/obj/cloth")->wear();   // 布衣
}

// 閒聊：一跪一掌之諾的敘述進行中不插話。
void idle_chat(string cmd)
{
    if( !query_temp(BUSY) ) command(cmd);
}

void init()
{
    ::init();
    add_action("do_kneel", "kneel");
}

// ------------------------------------------------------------------
// 敘述：steps 每項是一行（字串就交給 command()，函式就呼叫它），每行間隔 1 tick。
// 函式傳回 0 表示到此結束；傳回 -1 表示已經接上另一段敘述，這段不再往下。
// ------------------------------------------------------------------

private int still_here(object who)
{
    return objectp(who) && living(who) && environment(who) == environment();
}

void run(object who, mixed *steps, int i)
{
    mixed s, r = 1;

    if( !living(this_object()) || !still_here(who) || i >= sizeof(steps) ) {
        delete_temp(BUSY);
        return;
    }
    s = steps[i];
    if( stringp(s) ) command(s);
    else if( functionp(s) ) r = evaluate(s, who);
    if( r == -1 ) return;
    if( !r ) {
        delete_temp(BUSY);
        return;
    }
    call_out("run", TICK, who, steps, i + 1);
}

private void start(object who, mixed *steps)
{
    set_temp(BUSY, 1);
    run(who, steps, 0);
}

void cyn(string msg, object who)
{
    message_vision(CYN + msg + "\n" NOR, this_object(), who, 1);   // 敘述一行到底，不自動折行
}

int kneel_line(object who)
{
    message_vision(CYN "$N虔誠地跪了下去﹐準備受$n一跪一掌之諾。\n" NOR, who, this_object(), 1);
    return 1;
}

// 受掌：扣氣 100 - random(慧根)，最少 1；氣見底就昏倒（由人物自己的心跳處理）。
void strike(object who)
{
    int dmg = 100 - random(who->query_attr("wis"));

    if( dmg < 1 ) dmg = 1;
    who->consume_stat("kee", dmg, this_object());
}

int strike_first(object who)
{
    cyn("$N緩聲說完突然雙掌一開﹐吐氣揚聲﹐啪﹗一聲朝$n前胸拍了過去﹗", who);
    strike(who);
    return 1;
}

int strike_again(object who)
{
    cyn("$N說完﹐氣凝雙掌﹐喝﹗的一聲﹐兩股巨大的掌力如急湍朝$n捲來﹗", who);
    strike(who);
    return 1;
}

int chant_line(string line, object who)
{
    cyn("$N緩緩唸著﹕" + line, who);
    return 1;
}

mixed *stage2_steps();

// ------------------------------------------------------------------
// 第一拜：骰慧根，過了才能接第二拜（敘述過不過都一樣）。
// ------------------------------------------------------------------

int roll_first(object who)
{
    if( random(who->query_attr("wis")) > STAGE2_ROLL ) who->set(Q_STEP, 1);
    return 0;
}

mixed *first_steps()
{
    return ({
        (: kneel_line :),
        "say 這位施主﹐老衲並無意傷人﹐實乃施主相逼﹗要老衲行一跪一掌之諾……施主你可小心了﹗",
        (: strike_first :),
        "emote 哀聲嘆氣一會﹐滿臉愁容地瞧著自己的雙手。",
        "say 手啊……你可打傷人了……",
        (: roll_first :),
    });
}

// ------------------------------------------------------------------
// 第二拜：再受一掌，不骰；拜完就能接第三拜。
// ------------------------------------------------------------------

int pass_second(object who)
{
    who->set(Q_STEP, 2);
    return 0;
}

mixed *second_steps()
{
    return ({
        (: kneel_line :),
        "emote 清淚一灑。",
        "say 這位施主又是何苦來受老衲這一跪一掌之諾呢……﹖",
        (: strike_again :),
        "say 施主就別再令老衲為難了吧……",
        (: pass_second :),
    });
}

// ------------------------------------------------------------------
// 第三拜：誰先拜完第三拜，二念就改跟隨、保護誰。
// ------------------------------------------------------------------

int follow_who(object who)
{
    set_leader(who);
    message_vision(CYN "$N決定開始跟隨$n一起行動。\n" NOR, this_object(), who, 1);
    guard_ob(who);   // 顯示「二念老僧開始保護你。」；原本保護的人會看到「不再保護你了」
    return 1;
}

// 送到太乙觀前庭為止（使用者定案，2026-12-13）：跟隨的人從前庭往觀門走，二念不跟上，
// 留下一句話，取消跟隨與保護，回到氣穴房。
#define SEND_OFF_FROM "/d/taiyi/courtyard"
#define SEND_OFF_TO   "/d/taiyi/gate"
#define HOME_ROOM     "/d/chin/maze3"

int follow_me(object ob, string dir)
{
    object here = environment(), home;
    string line = "施主此去已是萬惡源﹐老衲就不跟上了﹐這就回去替施主祈福消災。";

    if( ob != query_leader() || !living(this_object()) || !here
    ||  base_name(here) != SEND_OFF_FROM
    ||  !environment(ob) || base_name(environment(ob)) != SEND_OFF_TO )
        return ::follow_me(ob, dir);

    command("say " + line);
    tell_object(ob, CYN "你聽見身後的二念老僧說道﹕" + line + "\n" NOR);
    set_leader(0);
    guard_ob(0);   // 顯示「二念老僧不再保護你了。」
    if( query_temp(ASKED) == ob ) delete_temp(ASKED);

    if( !objectp(home = load_object(HOME_ROOM)) ) return 0;
    message("vision", "二念老僧雙手合十﹐轉身往來路緩步而去。\n", here, this_object());
    if( move(home) )
        message("vision", "二念老僧緩步走了過來﹐在牆下盤膝坐下。\n", home, this_object());
    return 0;
}

int ask_chant(object who)
{
    command("say 施主……老衲誦段清境白雲堂的「普心斷慾咒」來消你心中魔障好嗎……﹖");
    set_temp(ASKED, who);
    set_temp(ASKED_AT, time());
    return 0;
}

int enter_stage2(object who)
{
    who->set(Q_STAGE, 2);
    who->delete(Q_STEP);
    command("emote 收掌而立﹐怔怔地思考起來。");
    return 1;
}

mixed *stage2_steps()
{
    return ({
        (: kneel_line :),
        (: enter_stage2 :),
        "say 我這還算是佛家人麼……",
        "say 看來這真是老衲的宿命了﹐我不入地獄﹐還有誰肯入呢……﹖",
        "emote 往前方的通道望去﹐臉上充滿了莫明的神情。",
        "emote 「嗯」的一聲﹐一副欲言又止的樣子。",
        "emote 望空高喊﹕加油﹗﹗",
        (: follow_who :),
        "emote 愉快地微笑著。",
        "emote 「嗯」的一聲﹐一副欲言又止的樣子。",
        (: ask_chant :),
    });
}

// ------------------------------------------------------------------
// 普心斷慾咒
// ------------------------------------------------------------------

int finish_chant(object who)
{
    int n;

    tell_object(who, CYN "（你靜靜聽完「普心斷慾咒」頓覺全身三萬六千個毛孔無不舒服﹗）\n" NOR);
    n = 50 + random(who->query_attr("wis"));
    who->supplement_stat("gin", n);
    who->supplement_stat("kee", n);
    if( undefinedp(who->query_skills()[QUEST_SKILL]) && SKILL_D(QUEST_SKILL)->valid_learn(who) )
        who->improve_skill_exact(QUEST_SKILL, 1);
    return 0;
}

mixed *chant_steps()
{
    mixed *steps = ({
        "say 老衲這就將經文誦出﹐至於體會深淺就得看施主慧根了……",
        "emote 緩緩誦起經來……",
    });
    string line;

    foreach(line in ({ "天道正存﹐慈心正明", "世間迴輪﹐因果渾循", "皮肉敗囊﹐七情六慾",
                       "塵間俗生﹐難脫其擒", "數十寒暑﹐空得爭與", "飯囊一棄﹐方知佛心",
                       "善哉……善哉……" }))
        steps += ({ (: chant_line, line :) });
    return steps + ({ "emote 低頭沉思。", (: finish_chant :) });
}

void relay_say(object who, string msg)
{
    if( !userp(who) || query_temp(ASKED) != who ) return;
    if( query_temp(BUSY) || !living(this_object()) ) return;
    if( time() - query_temp(ASKED_AT) > WAIT_YES ) {
        delete_temp(ASKED);
        return;
    }
    if( strsrch(msg, "好") < 0 || strsrch(msg, "不") >= 0 ) return;
    delete_temp(ASKED);
    start(who, chant_steps());
}

// ------------------------------------------------------------------
// 跪拜
// ------------------------------------------------------------------

int do_kneel(string arg)
{
    object me = this_player();

    if( !arg || !id(arg) ) return 0;
    if( !living(this_object()) ) return 0;
    if( query_temp(BUSY) ) {
        write("二念老僧正自出神﹐沒有理會你。\n");
        return 1;
    }
    if( is_fighting() || me->is_fighting() ) {
        write("刀兵相見之際﹐二念老僧無暇受你這一跪。\n");
        return 1;
    }

    // 條件不符：不受跪、不扣氣、不進入任何階段。
    if( me->query("gender") != "male" ) {
        start(me, ({ (: kneel_line :), "emote 雙手合十。",
            "say 女施主請起﹐老衲這一掌之諾﹐不是為女施主而設的。" }));
        return 1;
    }
    if( me->query_attr("wis") < 24 ) {
        start(me, ({ (: kneel_line :),
            "say 施主慧根未足﹐便是受了老衲這一掌﹐也悟不得什麼﹐請回吧。" }));
        return 1;
    }
    if( me->query_stat_maximum("kee") < MIN_KEE ) {
        start(me, ({ (: kneel_line :), "say 施主根基尚淺﹐受不起老衲這一掌﹐請回吧。" }));
        return 1;
    }

    // 拜完第二拜、或早已拜完三拜的人跑第三拜（不出掌）。
    if( me->query(Q_STAGE) >= 2 || me->query(Q_STEP) >= 2 ) {
        start(me, stage2_steps());
        return 1;
    }
    if( me->query_stat("kee") < MIN_KEE ) {
        start(me, ({ (: kneel_line :), "emote 搖了搖頭。",
            "say 施主身上帶傷﹐再挨老衲一掌只怕撐不住了﹐先去歇歇吧。" }));
        return 1;
    }

    start(me, me->query(Q_STEP) == 1 ? second_steps() : first_steps());
    return 1;
}
