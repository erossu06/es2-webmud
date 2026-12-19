// /d/qiaoyin/npc/gamer.c — 喬陰縣 NPC：金錢賭坊老闆「逼機王」冷面鬼手（十八仔莊家）。
//
// 設計見 docs/GAMBLE_EIGHTEEN.md（使用者決定，2026-12-19）。
//   ● 系統做莊，每位下注的玩家都是閒家，各自擲骰、分別跟莊家比大小；一把最多 10 人。
//   ● 第一個人下注開局，30 秒內其他人可以加入；下注時只看錢夠不夠，開擲時才收錢。
//     開擲時斷線、下線或錢不夠的人跳過，不收錢，也不補骰。
//   ● 四顆骰子兩顆成對，另兩顆點數相加；兩對（雙對）算大的一對；四顆一樣是一色。
//     沒有成對或三顆一樣是「不成局」，重擲；最多擲三次，三次都不成局就判輸（莊家也一樣）。
//   ● 一色（之間比點數）> 十八（12 點）> … > 逼機（3 點）；平點時雙對 > 單對；同點莊家贏。
//   ● 贏了一賠一；莊閒都是一色而閒家贏時一賠二。
//   ● gamble 廣播頻道：停業中有人下注就廣播開業，閒置太久就廣播停業，每把結束報贏家。

#include <ansi.h>
#include <npc.h>
inherit F_VILLAGER;

// 開路的開關：0 = 測試中（北大街還沒開路），1 = 已開路（2026-12-19 開路，使用者指示）。
// 測試中 gamble 廣播只送到巫師 cuteming 的畫面、閒置 1 分鐘就停業；開路後全服廣播、閒置 10 分鐘停業。
#define ROAD_OPEN       1
#define TEST_WIZARD     "cuteming"

#define GOLD_VALUE      10000           // 一兩黃金 = 10000 文
#define MIN_BET         1               // 押注下限（兩黃金）
#define MAX_BET         50              // 押注上限（兩黃金）
#define MAX_PLAYERS     10              // 一把最多幾位閒家
#define JOIN_SECONDS    (ROAD_OPEN ? 30 : 5)    // 第一人下注後，幾秒內可以加入（測試期 5 秒）
#define MAX_THROWS      3               // 最多擲幾次
#define TICK            2               // 1 tick 約 2 秒
#define IDLE_SECONDS    (ROAD_OPEN ? 600 : 60)
#define GOLD_OB         "/obj/money/gold"

private mapping bets = ([]);            // 閒家 -> 押注（兩黃金）
private object *order = ({});           // 下注先後
private int rolling = 0;                // 開擲中
private int in_business = 0;            // 營業中（已廣播開業）

void end_round(string *winners);
void bank_throw(int n);
void player_throw(object who, int amount, int n, int *bank, string *winners);

void create()
{
    seteuid(getuid());
    set_name("冷面鬼手", ({ "gamer" }));
    set("nickname", "逼機王");
    set("title", "金錢賭坊老闆");
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "male");
    set("age", 48);
    set("long", @LONG
這人一張臉冷冰冰的，從來不見半點喜怒，一雙手卻白淨修長，指節靈活得像是會說話。江湖上傳說他年輕時曾連擲七把逼機，輸得傾家蕩產，後來卻靠著這雙手撐起了金錢賭坊。
LONG
    );
    set_power("C");
    setup();
    carry_object("/obj/cloth")->wear();
}

void init()
{
    ::init();
    add_action("do_bet", "bet");
}

// ───────────── gamble 頻道 ─────────────

void broadcast(string msg)
{
    object wiz;

    msg = HIR "【賭坊】" + msg + "\n" NOR;
    if( !ROAD_OPEN ) {
        if( objectp(wiz = find_player(TEST_WIZARD)) ) tell_object(wiz, msg);
        return;
    }
    message("channel:gamble", msg, filter_array(users(), (: environment($1) :)));
}

void close_business()
{
    if( !in_business || rolling || sizeof(bets) ) return;
    in_business = 0;
    broadcast("金錢賭坊由於目前沒有顧客，暫時停業。");
}

private void restart_idle_timer()
{
    remove_call_out("close_business");
    call_out("close_business", IDLE_SECONDS);
}

// ───────────── 骰子 ─────────────

private string face(int n) { return chinese_number(n); }

private string dice_string(int *d)
{
    return implode(map_array(sort_array(d, 1), (: face :)), "、");
}

// 傳回 ({ 等級, 點數, 雙對 })：
//   等級 3 = 一色（點數是骰面）；1 = 成局（點數 3～12）；0 = 不成局。
//   兩對算大的那一對；平點時雙對 > 單對（使用者指示，2026-12-19），所以第三格記是不是雙對。
private int *score(int *d)
{
    mapping c = ([]);
    int *v, *pairs = ({}), i, rest = 0;

    foreach(i in d) c[i]++;
    v = values(c);
    if( sizeof(c) == 1 ) return ({ 3, d[0], 0 });
    if( member_array(3, v) != -1 || member_array(2, v) == -1 ) return ({ 0, 0, 0 });
    foreach(i in keys(c)) if( c[i] == 2 ) pairs += ({ i });
    if( sizeof(pairs) == 2 ) {
        i = pairs[0] > pairs[1] ? pairs[0] : pairs[1];
        return ({ 1, i * 2, 1 });
    }
    foreach(i in d) if( i != pairs[0] ) rest += i;
    return ({ 1, rest, 0 });
}

private string score_name(int *s)
{
    if( s[0] == 3 ) return "一色（四個" + face(s[1]) + "）";
    if( s[1] == 12 ) return s[2] ? "十八（雙對）" : "十八";
    if( s[1] == 3 ) return "逼機";
    return chinese_number(s[1]) + "點" + (s[2] ? "（雙對）" : "");
}

// 閒家 a 是否贏莊家 b：先比等級，再比點數，平點時雙對贏單對；全部一樣是同點，莊家贏。
private int beats(int *a, int *b)
{
    int i;

    for(i = 0; i < 3; i++)
        if( a[i] != b[i] ) return a[i] > b[i];
    return 0;
}

private int same(int *a, int *b) { return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]; }

// 擲骰的畫面：who 是 0 代表莊家。
// 閒家的骰子敘述上是閒家自己擲，點數一樣由系統決定（使用者指示，2026-12-19）。
private void show_throw(object who, string msg)
{
    object room = environment();

    if( !who ) who = this_object();
    // 擲骰的人在賭桌邊：自己看到「你」，旁人看到名字；不在桌邊就只告訴房間。
    if( environment(who) == room ) message_vision("$N" + msg + "\n", who);
    else tell_room(room, who->name(1) + msg + "\n");
}

// 擲一次：成局（或已擲滿三次）傳回分數，否則傳回 0，由呼叫的人隔 1 tick 再擲。
// 不成局時莊家不說話，直接隔 1 tick 再擲（使用者指示，2026-12-19）。
private int *throw_once(object who, int n)
{
    int *d = ({ random(6)+1, random(6)+1, random(6)+1, random(6)+1 }), *s = score(d);

    if( n == 1 )
        show_throw(who, "抓起四顆骰子往碗裡一撒，骰子叮噹亂轉，停下來是" + dice_string(d) + "。");
    else
        show_throw(who, "撿起骰子再擲，骰子又在碗裡滾了一陣，停下來是" + dice_string(d) + "。");
    if( s[0] || n >= MAX_THROWS ) return s;
    return 0;
}

// ───────────── 下注 ─────────────

private int afford(object who, int amount)
{
    return who->pay_money(amount * GOLD_VALUE, 1);
}

int do_bet(string arg)
{
    object me = this_player();
    int amount;

    if( !arg || sscanf(arg, "%d", amount) != 1 )
        return notify_fail("你要押幾兩黃金？\n");
    if( rolling ) {
        command("say 骰子已經落碗了，客官等下一把吧。");
        return 1;
    }
    if( !undefinedp(bets[me]) ) {
        command("say 客官這把已經下過注了，買定離手。");
        return 1;
    }
    if( amount < MIN_BET || amount > MAX_BET ) {
        command("say 本坊的規矩，一把最少押一兩黃金，最多五十兩。");
        return 1;
    }
    if( sizeof(bets) >= MAX_PLAYERS ) {
        command("say 這把桌邊已經坐滿了，客官等下一把吧。");
        return 1;
    }
    if( !afford(me, amount) ) {
        command("say 客官身上的錢不夠這個數。");
        return 1;
    }

    bets[me] = amount;
    order += ({ me });
    message_vision("$N在賭桌上押了" + chinese_number(amount) + "兩黃金。\n", me);

    if( sizeof(bets) == 1 ) {
        if( !in_business ) {
            in_business = 1;
            broadcast("金錢賭坊開業囉！歡迎舊雨新知蒞臨金錢賭坊。");
        }
        remove_call_out("close_business");
        command("say 好！這位客官押" + chinese_number(amount) + "兩黃金，還有哪位要下注，趕緊來！");
        if( JOIN_SECONDS > 10 ) call_out("last_call", JOIN_SECONDS - 10);
        call_out("start_round", JOIN_SECONDS);
    } else
        command("say 這位客官也押" + chinese_number(amount) + "兩黃金！");
    return 1;
}

void last_call()
{
    if( rolling || !sizeof(bets) ) return;
    command("say 就要開骰了，還有誰要下注？");
}

// ───────────── 開擲 ─────────────

void start_round()
{
    order = filter_array(order, (: objectp :));
    if( !sizeof(order) ) {
        bets = ([]);
        restart_idle_timer();
        return;
    }
    rolling = 1;
    command("say 買定離手！");
    bank_throw(1);
}

// 莊家擲骰：不成局隔 1 tick 再擲，成局或擲滿三次就輪到閒家。
void bank_throw(int n)
{
    int *bank = throw_once(0, n);

    if( !bank ) {
        call_out("bank_throw", TICK, n + 1);
        return;
    }
    if( bank[0] ) command("say 莊家" + score_name(bank) + "！");
    else command("say 三把都不成局，莊家認栽！");
    call_out("next_player", TICK, bank, ({}));
}

private void pay(object who, int amount)
{
    object gold = new(GOLD_OB);

    gold->set_amount(amount);
    if( gold->move(who) ) return;
    tell_object(who, "黃金太重，你拿不動，掉在地上了。\n");
    gold->move(environment(who));
}

// 輪到下一位閒家：開擲時才收錢；斷線、下線、錢不夠的人跳過。每位之間停 1 tick。
void next_player(int *bank, string *winners)
{
    object who;
    int amount;

    while( sizeof(order) ) {
        who = order[0];
        order = order[1..];
        if( !objectp(who) ) continue;
        amount = bets[who];
        map_delete(bets, who);
        // 斷線、下線的人跳過，不收錢、不補骰。
        if( !interactive(who) ) continue;
        if( !who->pay_money(amount * GOLD_VALUE) ) {
            command("say " + who->name(1) + "身上的錢不夠，這把就算了。");
            continue;
        }
        player_throw(who, amount, 1, bank, winners);
        return;
    }
    end_round(winners);
}

// 閒家擲骰：不成局隔 1 tick 再擲；成局或擲滿三次就結算。
void player_throw(object who, int amount, int n, int *bank, string *winners)
{
    int *s, win, mult;

    if( !objectp(who) ) {           // 擲到一半下線：錢已收，這把算莊家的
        call_out("next_player", TICK, bank, winners);
        return;
    }
    s = throw_once(who, n);
    if( !s ) {
        call_out("player_throw", TICK, who, amount, n + 1, bank, winners);
        return;
    }
    if( !s[0] ) {
        win = 0;
        command("say " + who->name(1) + "三把都不成局，這把算莊家的。");
    } else if( !bank[0] ) {
        win = 1;
        command("say " + who->name(1) + score_name(s) + "，莊家沒成局，" + who->name(1) + "贏！");
    } else if( beats(s, bank) ) {
        win = 1;
        command("say " + who->name(1) + score_name(s) + "，" + who->name(1) + "贏！");
    } else {
        win = 0;
        command("say " + who->name(1) + score_name(s)
            + (same(s, bank) ? "，同點莊家贏。" : "，莊家贏。"));
    }
    if( win ) {
        mult = (s[0] == 3 && bank[0] == 3) ? 2 : 1;
        pay(who, amount * (mult + 1));
        tell_object(who, "你贏了" + chinese_number(amount * mult) + "兩黃金。\n");
        winners += ({ who->name(1) + "(" + capitalize(who->query("id")) + ")" });
    } else
        tell_object(who, "你輸了" + chinese_number(amount) + "兩黃金。\n");
    if( sizeof(order) ) call_out("next_player", TICK, bank, winners);
    else end_round(winners);
}

void end_round(string *winners)
{
    rolling = 0;
    bets = ([]);
    order = ({});
    if( sizeof(winners) ) broadcast("本回合由" + implode(winners, "、") + "贏。");
    else broadcast("本回合由莊家贏。");
    restart_idle_timer();
}
