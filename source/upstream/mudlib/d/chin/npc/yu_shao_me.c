// /d/chin/npc/yu_shao_me.c — 舊站 NPC：語小梅（Yu shao me）。2026-12-10 搬到青邪宮，站在草原入口 F42。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）；等級、強度、兩把黑鋼短刃依 docs/maps/八穴鬼徑與NPC.xlsx（2026-12-10）。
放在青邪宮草原入口（F42）。
尚未製作的裝備（先空著）：虹綢帶(Rainbow belt)。
女兒村匕法【正吞】【反咬】解謎（舊站流程，使用者同意，2026-12-17；2026-12-20 使用者調整對話與標記；
設計 docs/martial_arts/盜賊_女兒村匕法.md）：
  0. 有玩家走進來，停頓 1 tick 後她焦急地喃喃自語，提起小雪雪。
  1. 對她說「小雪雪」：她分幾句（每句隔 1 tick）說出走失的小金鼠，全部講完才在玩家身上下
     「尋找小金鼠」的暫時標記；中途離開就不出聲、不下標記。
  2. 到草原找小金鼠，依序說「小雪雪」「女兒村」「語小梅」，用老牛筋把牠綁住（d/chin/npc/golden_rat.c）。
  3. 把綁著小金鼠的老牛筋交給她：清除尋找標記、改下「已交還」標記；她道謝（兩句隔 1 tick）。
  4. 說「武功」或「功夫」：女盜賊學會正吞與反咬；其他人拿到一兩黃金；早就學會的人隔 1 tick 也拿到一兩黃金。
     給了獎勵才清除「已交還」標記。
*/
#include <ansi.h>

inherit "/custom/legacy_npc/legacy_npc";

#define TENDON      "/d/chin/npc/obj/ox_tendon"
#define RIGHT       "rightdagger"
#define LEFT        "leftdagger"
#define Q_ASKED     "daughter_dagger/asked"      // 玩家 temp：聽她說完小雪雪的事（尋找小金鼠的標記）
#define Q_RETURNED  "daughter_dagger/returned"   // 玩家 temp：把小金鼠送回來了
#define PAUSE       2                            // 停頓 1 tick

private int learned(object who, string sk)
{
    return who->query_skill(sk, 1) > 0
        || who->query_learn(sk) >= who->skill_threshold(sk, who->skill_entry_level(sk));
}

private int still_here(object who)
{
    return objectp(who) && environment(who) == environment() && living(this_object());
}

private string you(object who)
{
    return who->query("gender") == "female" ? "妳" : "你";
}

void init()
{
    ::init();
    if( userp(this_player()) ) {
        remove_call_out("worry");
        call_out("worry", PAUSE, this_player());
    }
}

void worry(object who)
{
    if( !still_here(who) || is_fighting() ) return;
    command("emote 露出焦急的表情，喃喃自語道：小雪雪你到底跑哪去了");
}

void relay_say(object who, string msg)
{
    if( !objectp(who) || !userp(who) || !stringp(msg) || !living(this_object()) ) return;
    if( strsrch(msg, "小雪雪") >= 0 ) {
        call_out("tell_rat", 1, who);
        return;
    }
    if( (strsrch(msg, "武功") >= 0 || strsrch(msg, "功夫") >= 0) && who->query_temp(Q_RETURNED) )
        call_out("reward", 1, who);
}

/* 說小雪雪的事：每句隔 1 tick，說話的人離開就停；全部講完才下尋找標記。 */
void tell_rat(object who)
{
    if( !still_here(who) ) return;
    command("emote 眼睛一亮，急急地迎上前來。");
    command("say 你見過小雪雪嗎？牠是我養的小金鼠，前幾天一溜煙鑽進北邊的草原就不見了。");
    call_out("tell_rat_timid", PAUSE, who);
}

void tell_rat_timid(object who)
{
    if( !still_here(who) ) return;
    command("say 小雪雪膽子小得很，有點風吹草動就會被驚嚇到，牠也只認得我的名字。");
    call_out("tell_rat_ask", PAUSE, who);
}

void tell_rat_ask(object who)
{
    if( !still_here(who) ) return;
    command("say 但如果陌生人叫牠，牠可能還是會先看看是不是我，" + you(who) + "可以幫我找找嗎？");
    command("emote 咬著下唇，眼眶都紅了。");
    who->set_temp(Q_ASKED, 1);
}

int accept_object(object who, object ob)
{
    if( base_name(ob) != TENDON || !ob->query("bound_rat") ) {
        command("say 這是什麼呀？我只想找回我的小雪雪。");
        return 0;
    }
    who->delete_temp(Q_ASKED);
    who->set_temp(Q_RETURNED, 1);
    call_out("drop_tendon", 0, ob);
    call_out("thank", 1, who);
    return 1;
}

void drop_tendon(object ob)
{
    if( objectp(ob) ) destruct(ob);
}

void thank(object who)
{
    if( !still_here(who) ) return;
    command("emote 一把將小雪雪捧在手心，臉頰貼著牠的金毛蹭了又蹭。");
    command("say 小雪雪！你這個小壞蛋，害人家找得好苦！");
    call_out("thank_more", PAUSE, who);
}

void thank_more(object who)
{
    if( !still_here(who) ) return;
    command("say 謝謝" + you(who) + "幫我把小雪雪找回來，我身上沒什麼好東西，不過女兒村的功夫倒是會一點。");
}

private void give_gold(object who)
{
    object gold = new("/obj/money/gold");

    who->delete_temp(Q_RETURNED);
    if( !objectp(gold) ) return;
    if( gold->move(who) )
        message_vision(CYN "$N塞給$n一兩黃金。\n" NOR, this_object(), who, 1);
    else {
        gold->move(environment());
        message_vision(CYN "$N把一兩黃金放在$n腳邊。\n" NOR, this_object(), who, 1);
    }
}

void reward(object who)
{
    if( !still_here(who) || !who->query_temp(Q_RETURNED) ) return;
    if( !SKILL_D(RIGHT)->valid_learn(who) ) {
        if( who->query("gender") == "female" )
            command("say 女兒村的匕法不適合妳，妳學了也練不來。這一兩黃金妳收下吧，就當是謝禮。");
        else {
            message_vision(CYN "$N上上下下打量了$n一番，噗哧一聲笑了出來。\n" NOR, this_object(), who, 1);
            command("say 女兒村的匕法只傳女兒家，這一兩黃金你收下吧，就當是謝禮。");
        }
        give_gold(who);
        return;
    }
    if( learned(who, RIGHT) && learned(who, LEFT) ) {
        command("say 我的功夫妳不是早就學會了嗎？");
        remove_call_out("pay_learned");
        call_out("pay_learned", PAUSE, who);
        return;
    }
    who->delete_temp(Q_RETURNED);
    command("emote 開心地拍起手來。");
    command("say 好呀，我教妳女兒村的防身匕法，妳可要看仔細囉！");   // 學得成的一定是女盜賊
    message_vision(CYN "$N右手正握、左手反握兩把短刃，一吞一咬地把女兒村匕法比劃給$n看。\n" NOR,
        this_object(), who, 1);
    foreach( string sk in ({ RIGHT, LEFT }) )
        if( !learned(who, sk) )
            who->improve_skill_exact(sk, who->skill_threshold(sk, who->skill_entry_level(sk))
                - who->query_learn(sk));
}

/* 早就學會的人：隔 1 tick 改給報酬。 */
void pay_learned(object who)
{
    if( !still_here(who) || !who->query_temp(Q_RETURNED) ) return;
    command("say 還是讓我給" + you(who) + "點報酬答謝吧。");
    give_gold(who);
}

void create()
{
    seteuid(getuid());
    set_name("語小梅", ({ "yu shao me", "yu", "me" }));
    set("title", "女兒村弟子");
    set_race("human");
    set_class("thief");
    set_level(40);
    set("gender", "female");
    set("age", 15);
    set("long",
        "她擦了擦從額頭上流下的汗水，一臉焦急地望著草原的彼端……一張鵝蛋瓜子臉，透著些許的緋紅，兩顆可愛的小虎牙咬著下唇，你見到她苦惱的模樣，不禁有些心疼……\n");
    set_power("S");
    setup();
    carry_object("/d/npc/obj/white_dress")->wear();   // 白綢羽衫
    carry_object("/d/npc/obj/black_iron_dagger")->wield();   // 黑鋼短刃（右手）
    carry_object("/d/npc/obj/black_iron_dagger")->wield("secondhand dagger");   // 黑鋼短刃（左手）
}
