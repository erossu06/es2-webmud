// /d/arena/npc/chang.c — 擂台仲裁官 張副將（Chang the Arbitrator），坐鎮武威營擂台小看台。
// 舊站人物（es2tips〈自動擂台比武〉），流程照使用者指示（2026-12-19）：
//   跟他提「比武」：台上沒人比武時說每場五兩黃金，交錢就開一局（第一個人開局、全頻廣播）；
//   候場中交錢就一起在看台候著，開打才一起送上台；開打後說台上還有幾人在比武、請等待。
// 比武流程見 /daemon/misc/arena_d.c；區域文件見 docs/AREA_ARENA.md。

#include <npc.h>
#include <ansi.h>

inherit F_SOLDIER;

#define ARENA_D "/daemon/misc/arena_d"

void create()
{
    seteuid(getuid());
    set_name("張副將", ({ "chang arbitrator", "chang", "arbitrator" }));
    set("title", "擂台仲裁官");
    set_race("human");
    set_class("soldier");
    set_level(50);
    set("gender", "male");
    set("age", 45);
    set("long", "張副將是武威營派來主持擂台的將官，國字臉上留著一部短鬚，大馬金刀地坐在虎皮太師椅上，台上的一招一式都逃不過他的眼睛。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 捋著短鬚，目不轉睛地盯著擂台。" :),
        (: command, "say 擂台上拳腳無眼，上去之前可得想清楚了。" :),
    }));
    set_power("A");
    setup();
    carry_object("/d/npc/obj/iron_helmet")->wear();
    carry_object("/d/npc/obj/ring_armor")->wear();
    carry_object("/d/npc/obj/clothboot")->wear();
}

int accept_fight() { return 0; }

private string fee_str()
{
    return chinese_number(ARENA_D->query_fee() / 10000) + "兩黃金";
}

void accept_inquiry(object who, string key)
{
    int n;

    if( member_array(key, ({ "比武", "擂台", "報名", "比武大會", "規定" })) == -1 ) {
        command("say 本將只管擂台上的事，想比武就說一聲。");
        return;
    }
    switch( ARENA_D->query_state() ) {
    case 0:
        command("say 擂台比武每場收" + fee_str() + "，交給本將就替你開一局，在看台候著，鑼聲一響再送你上台。");
        break;
    case 1:
        command("say 這一局正在等人報名，交" + fee_str() + "給本將，開打時一起送上去。");
        break;
    case 2:
    case 3:
        n = sizeof(ARENA_D->query_fighters());
        command("say 目前台上還有" + chinese_number(n) + "人在比武中，請稍候。");
        break;
    default:
        command("say 這一場剛分出勝負，稍候片刻再來。");
    }
}

int accept_object(object who, object ob)
{
    string block;

    if( !ob->query("money_id") ) return 0;
    if( !userp(who) ) return 0;
    if( who->query("life_form") == "ghost" ) {
        command("say 你這副模樣還想上台？先去城隍廟還了陽再說。");
        return 0;
    }
    if( block = ARENA_D->query_join_block(who) ) {
        switch( block ) {
        case "joined":
            command("say 你已經報過名了，在看台候著便是。");
            break;
        case "cooling":
            command("say 這一場剛分出勝負，稍候片刻再來。");
            break;
        default:
            command("say 目前台上還有" + chinese_number(sizeof(ARENA_D->query_fighters()))
                + "人在比武中，請稍候。");
        }
        return 0;
    }
    if( ob->value() != ARENA_D->query_fee() ) {
        command("say 一場不多不少，就收" + fee_str() + "。");
        return 0;
    }
    // 等交錢的訊息先出來，再記名候場。
    call_out("send_up", 0, who);
    return 1;
}

void send_up(object who)
{
    object gold;

    if( !objectp(who) ) return;
    if( environment(who) == environment() && ARENA_D->join(who) ) return;

    // 交錢之後局勢變了（例如剛好開打），把錢退回去。
    gold = new("/obj/money/gold");
    gold->set_amount(ARENA_D->query_fee() / 10000);
    if( !gold->move(who) ) gold->move(environment(who));
    tell_object(who, "張副將把五兩黃金退還給你。\n");
    command("say 台上的局勢有變，這筆錢你先收回去。");
}
