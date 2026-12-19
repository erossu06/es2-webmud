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
//   ● 玩家對賭（使用者決定，2026-12-19）：老闆閒置時 gamble <兩數> with <ID> 發起（50～500 兩），
//     發起人當莊、受邀者當閒；受邀者 30 秒內 accept、nod 或 say 可以之類的話才成立。成立時檢查雙方的錢，
//     之後 30 秒場外加賭：旁觀者 bet <1-10> for 莊/閒，押莊、押閒各自總額不超過賭金一半，超過的那注不收。
//     旁觀者跟所押的一方共進退：押中由贏家從獎金一賠一賠付，押錯的錢輸給所押的那一方。
//     同點、兩人都三次不成局是和局，全部退回。系統不抽成。開擲時才收錢。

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
#define SYCEE_OB        "/obj/money/sycee"
#define SYCEE_GOLD      100     // 一個金元寶 = 一百兩黃金
#define DUEL_MIN        50              // 對賭賭金下限（兩黃金）
#define DUEL_MAX        500             // 對賭賭金上限
#define SIDE_MIN        1               // 場外加賭下限
#define SIDE_MAX        10              // 場外加賭上限
#define DUEL_SECONDS    30              // 邀請等候、場外加賭的時間

private mapping bets = ([]);            // 閒家 -> 押注（兩黃金）
private object *order = ({});           // 下注先後
private int rolling = 0;                // 開擲中
private int in_business = 0;            // 營業中（已廣播開業）

// 玩家對賭
private int duel_state = 0;             // 0 沒有；1 邀請中；2 場外加賭中；3 開擲中
private object duelist_a, duelist_b;    // 莊（發起人）、閒（受邀者）
private int duel_stake;                 // 賭金（兩黃金）
private mapping side_bets = ([]);       // 旁觀者 -> ({ 押哪邊 0 莊 / 1 閒, 兩數 })
private object *side_order = ({});
private mapping duel_banned = ([]);    // 被拒絕或沒回應的發起人：下一局賭局結束前不能再發起
private string *duel_names = ({});     // 開擲前記下的「稱號名字(Id)」，人中途離線也報得出來

void end_round(string *winners);
void bank_throw(int n);
void player_throw(object who, int amount, int n, int *bank, string *winners);
void duel_agree(object who);
void duel_throw(int which, int n, int *first);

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
    add_action("do_gamble", "gamble");
    add_action("do_accept", "accept");
    add_action("do_nod", "nod");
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
    if( !in_business || rolling || sizeof(bets) || duel_state ) return;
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
// 對賭中、人不在賭坊的賭客（還在線上的）。
private object *away_duelists()
{
    object *list = ({});

    if( duel_state < 2 ) return list;
    foreach(object d in ({ duelist_a, duelist_b }))
        if( objectp(d) && environment(d) != environment() ) list += ({ d });
    return list;
}

// 對賭時老闆說話：賭坊裡的人照常聽到，離開賭坊的賭客也另外看到同一句。
private void duel_say(string msg)
{
    command("say " + msg);
    foreach(object d in away_duelists())
        tell_object(d, name() + "說道﹕" + msg + "\n");
}

private void show_throw(object who, string msg)
{
    object room = environment();

    if( !who ) who = this_object();
    // 擲骰的人在賭桌邊：自己看到「你」，旁人看到名字；不在桌邊就只告訴房間。
    if( environment(who) == room ) message_vision("$N" + msg + "\n", who);
    else tell_room(room, who->name(1) + msg + "\n");
    // 對賭中離開賭坊的人照樣看得到擲骰；輪到自己時看到的是老闆代擲（使用者指示，2026-12-19）。
    foreach(object d in away_duelists())
        tell_object(d, d == who ? name() + "替你" + msg + "\n" : who->name(1) + msg + "\n");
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

int side_bet(object me, string arg);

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
    if( duel_state || strsrch(arg, " for ") != -1 ) return side_bet(me, arg);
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

// 付錢：滿一百兩的部分付金元寶，零頭付黃金（使用者決定，2026-12-19）。
private void give_money(object who, string file, int amount)
{
    object ob;

    if( amount <= 0 ) return;
    ob = new(file);
    ob->set_amount(amount);
    if( ob->move(who) ) return;
    tell_object(who, ob->name() + "太重，你拿不動，掉在地上了。\n");
    ob->move(environment(who));
}

private void pay(object who, int amount)
{
    give_money(who, SYCEE_OB, amount / SYCEE_GOLD);
    give_money(who, GOLD_OB, amount % SYCEE_GOLD);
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
    duel_banned = ([]);
    bets = ([]);
    order = ({});
    if( sizeof(winners) ) broadcast("本回合由" + implode(winners, "、") + "贏。");
    else broadcast("本回合由莊家贏。");
    restart_idle_timer();
}

// ───────────── 玩家對賭 ─────────────

private string duel_name(object who) { return who->rank() + who->name(1); }
private string duel_id(object who) { return duel_name(who) + "(" + capitalize(who->query("id")) + ")"; }

private void reset_duel()
{
    remove_call_out("duel_invite_timeout");
    remove_call_out("duel_last_call");
    remove_call_out("duel_start");
    duel_state = 0;
    duelist_a = duelist_b = 0;
    duel_stake = 0;
    duel_names = ({});
    side_bets = ([]);
    side_order = ({});
    restart_idle_timer();
}

int do_gamble(string arg)
{
    object me = this_player(), target;
    int amount;
    string id;

    if( !arg || sscanf(arg, "%d with %s", amount, id) != 2 )
        return notify_fail("你要跟誰對賭幾兩黃金？\n");
    if( rolling || sizeof(bets) || duel_state ) {
        command("say 桌上正有賭局，客官等這一把了結再說。");
        return 1;
    }
    if( !objectp(target = present(id, environment())) || !userp(target) || target == me ) {
        command("say 客官要跟誰對賭？這裡沒有這個人。");
        return 1;
    }
    if( amount < DUEL_MIN || amount > DUEL_MAX ) {
        command("say 本坊的對賭，最少五十兩黃金，最多五百兩。");
        return 1;
    }
    if( duel_banned[me->query("id")] ) {
        command("say 客官方才的邀約沒談成，等下一局了結再說吧。");
        return 1;
    }

    duel_state = 1;
    duelist_a = me;
    duelist_b = target;
    duel_stake = amount;
    remove_call_out("close_business");
    message_vision("$N向$n提出對賭" + chinese_number(amount) + "兩黃金。\n", me, target);
    command("say 這位客官要與" + target->name(1) + "對賭" + chinese_number(amount)
        + "兩黃金，" + target->name(1) + "意下如何？");
    call_out("duel_invite_timeout", DUEL_SECONDS);
    return 1;
}

// 回絕或逾時：發起人在下一局賭局結束前不能再發起（使用者指示，2026-12-19）。
private void duel_refused(string msg)
{
    if( objectp(duelist_a) ) duel_banned[duelist_a->query("id")] = 1;
    command("say " + msg);
    reset_duel();
}

void duel_invite_timeout()
{
    if( duel_state != 1 ) return;
    duel_refused((objectp(duelist_b) ? duelist_b->name(1) : "對方") + "沒有回應，這場對賭作罷。");
}

int do_accept(string arg)
{
    if( duel_state != 1 || this_player() != duelist_b ) return 0;
    duel_agree(this_player());
    return 1;
}

// nod：不帶 ID、或對著發起人才算（對別人點頭不算）；只在被邀請的那段時間有效；表情照常做出來。
int do_nod(string arg)
{
    if( duel_state == 1 && this_player() == duelist_b
    &&  (!arg || arg == "" || duelist_a->id(arg)) )
        call_out("duel_agree", 0, this_player());
    return 0;
}

// say：整句只有同意或拒絕的短話才算，避免聊天時誤觸。
#define AGREE_WORDS  ({ "可以", "好", "好啊", "好的", "ok", "okay", "行", "沒問題", "來吧", "成交", "同意", "奉陪", "yes" })
#define REFUSE_WORDS ({ "不要", "不行", "不賭", "不了", "算了", "no", "不" })

void relay_say(object ob, string msg)
{
    string m;

    if( duel_state != 1 || ob != duelist_b || !stringp(msg) ) return;
    m = lower_case(replace_string(replace_string(replace_string(msg, "！", ""), "!", ""), "。", ""));
    m = replace_string(m, " ", "");
    if( member_array(m, AGREE_WORDS) != -1 ) call_out("duel_agree", 0, ob);
    else if( member_array(m, REFUSE_WORDS) != -1 )
        call_out("duel_refuse_say", 0, ob);
}

void duel_refuse_say(object who)
{
    if( duel_state != 1 || who != duelist_b ) return;
    duel_refused(who->name(1) + "不願意，這場對賭作罷。");
}

void duel_agree(object who)
{
    int ok = 1;

    if( duel_state != 1 || who != duelist_b ) return;
    remove_call_out("duel_invite_timeout");
    if( !objectp(duelist_a) || environment(duelist_a) != environment() ) {
        command("say 發起的客官人已經不在，這場對賭作罷。");
        reset_duel();
        return;
    }
    if( !duelist_a->pay_money(duel_stake * GOLD_VALUE, 1) ) {
        command("say " + duelist_a->name(1) + "攜帶銀兩不足，賭局不成立。");
        ok = 0;
    }
    if( !duelist_b->pay_money(duel_stake * GOLD_VALUE, 1) ) {
        command("say " + duelist_b->name(1) + "攜帶銀兩不足，賭局不成立。");
        ok = 0;
    }
    if( !ok ) {
        reset_duel();
        return;
    }
    duel_state = 2;
    duel_names = ({ duel_id(duelist_a), duel_id(duelist_b) });
    if( !in_business ) {
        in_business = 1;
        broadcast("金錢賭坊開業囉！歡迎舊雨新知蒞臨金錢賭坊。");
    }
    duel_say("莊家" + duel_name(duelist_a) + "發起對閒家" + duel_name(duelist_b) + "的"
        + chinese_number(duel_stake) + "兩黃金對賭，現在開始！");
    call_out("duel_open_side", TICK);
    call_out("duel_last_call", DUEL_SECONDS - 10);
    call_out("duel_start", DUEL_SECONDS);
}

void duel_open_side()
{
    if( duel_state != 2 ) return;
    duel_say("各位看官，場外加賭開始了！看好哪一邊就押哪一邊，押莊押閒，片刻之後開骰！");
}

void duel_last_call()
{
    if( duel_state != 2 ) return;
    duel_say("就要開骰了，場外還有誰要加賭？");
}

// 場外加賭：bet <1-10> for 莊/閒。
// 場外加賭的回覆只有下注的人聽得到，旁人不知道誰押了（使用者指示，2026-12-19）。
int side_bet(object me, string arg)
{
    int amount, side, *total = ({ 0, 0 });
    string which;
    object ob;

    if( !duel_state ) {
        tell_object(me, name() + "低聲對你說﹕現在桌上沒有對賭，要押就直接押莊家。\n");
        return 1;
    }
    if( duel_state == 1 ) {
        tell_object(me, name() + "低聲對你說﹕對賭還沒談成，客官稍等。\n");
        return 1;
    }
    if( duel_state == 3 ) {
        tell_object(me, name() + "低聲對你說﹕骰子已經落碗了，客官等下一把吧。\n");
        return 1;
    }
    if( sscanf(arg, "%d for %s", amount, which) != 2 ) {
        tell_object(me, name() + "低聲對你說﹕兩位客官正在對賭，要湊熱鬧就押莊或押閒。\n");
        return 1;
    }
    if( me == duelist_a || me == duelist_b ) {
        tell_object(me, name() + "低聲對你說﹕客官自己就在桌上，場外加賭就免了。\n");
        return 1;
    }
    if( which == "莊" || which == "banker" ) side = 0;
    else if( which == "閒" || which == "player" ) side = 1;
    else {
        tell_object(me, name() + "低聲對你說﹕客官要押莊還是押閒？\n");
        return 1;
    }
    if( !undefinedp(side_bets[me]) ) {
        tell_object(me, name() + "低聲對你說﹕客官這把已經押過了，買定離手。\n");
        return 1;
    }
    if( amount < SIDE_MIN || amount > SIDE_MAX ) {
        tell_object(me, name() + "低聲對你說﹕場外加賭最少一兩黃金，最多十兩。\n");
        return 1;
    }
    foreach(ob in keys(side_bets))
        if( objectp(ob) ) total[side_bets[ob][0]] += side_bets[ob][1];
    // 押莊、押閒各自的總額不超過賭金一半；超過的那一注不收，之後較小的仍可受理。
    if( (total[side] + amount) * 2 > duel_stake ) {
        tell_object(me, name() + "低聲對你說﹕押" + (side ? "閒" : "莊") + "的場外加賭已經夠多了，這注本坊不收。\n");
        return 1;
    }
    if( !afford(me, amount) ) {
        tell_object(me, name() + "低聲對你說﹕客官身上的錢不夠這個數。\n");
        return 1;
    }
    side_bets[me] = ({ side, amount });
    side_order += ({ me });
    // 加賭只有下注的人自己看到；對賭雙方不知道誰押了誰（使用者指示，2026-12-19）。
    ob = side ? duelist_b : duelist_a;
    tell_object(me, "你押了" + chinese_number(amount) + "兩黃金在"
        + (objectp(ob) ? ob->name(1) : "對賭的人") + "身上。\n");
    return 1;
}

// 開擲：這時才收錢。賭客不在或錢不夠就整局取消；旁觀者不在或錢不夠就跳過。
void duel_start()
{
    object ob, *paid = ({});

    if( duel_state != 2 ) return;
    foreach(ob in ({ duelist_a, duelist_b })) {
        if( !objectp(ob) || !interactive(ob) ) {
            duel_say("對賭的客官人不在了，這場對賭作罷。");
            reset_duel();
            return;
        }
        if( !ob->pay_money(duel_stake * GOLD_VALUE, 1) ) {
            duel_say(ob->name(1) + "攜帶銀兩不足，賭局不成立。");
            reset_duel();
            return;
        }
    }
    duelist_a->pay_money(duel_stake * GOLD_VALUE);
    duelist_b->pay_money(duel_stake * GOLD_VALUE);
    foreach(ob in side_order) {
        if( !objectp(ob) || undefinedp(side_bets[ob]) ) continue;
        if( !interactive(ob) ) { map_delete(side_bets, ob); continue; }
        if( !ob->pay_money(side_bets[ob][1] * GOLD_VALUE) ) {
            tell_object(ob, name() + "低聲對你說﹕客官身上的錢不夠，場外這注就算了。\n");
            map_delete(side_bets, ob);
            continue;
        }
        paid += ({ ob });
    }
    side_order = paid;
    duel_state = 3;
    duel_say("買定離手！");
    duel_throw(0, 1, 0);
}

// 擲骰：which 0 = 莊（發起人），1 = 閒（受邀者）。不成局隔 1 tick 再擲。
// 擲到一半下線的人算三次不成局。
void duel_throw(int which, int n, int *first)
{
    object who = which ? duelist_b : duelist_a;
    int *s;

    if( !objectp(who) ) s = ({ 0, 0, 0 });
    else if( !(s = throw_once(who, n)) ) {
        call_out("duel_throw", TICK, which, n + 1, first);
        return;
    }
    if( objectp(who) )
        duel_say((which ? "閒家" : "莊家") + who->name(1)
            + (s[0] ? score_name(s) + "！" : "三把都不成局！"));
    if( !which ) call_out("duel_throw", TICK, 1, 1, s);
    else call_out("duel_settle", TICK, first, s);
}

private void give_gold(object who, int amount)
{
    if( objectp(who) && amount > 0 ) pay(who, amount);
}

void duel_settle(int *a, int *b)
{
    object ob, winner, loser;
    int win_side, net, lost_side, *bet;
    string wname, lname;

    if( !a[0] && !b[0] || a[0] && b[0] && same(a, b) ) {
        // 和局：全部退回。
        duel_say("和局！賭金與場外加賭各自退回。");
        give_gold(duelist_a, duel_stake);
        give_gold(duelist_b, duel_stake);
        foreach(ob in side_order) if( objectp(ob) ) give_gold(ob, side_bets[ob][1]);
        broadcast(duel_names[0] + "與" + duel_names[1] + "對賭"
            + chinese_number(duel_stake) + "兩黃金，和局。");
        duel_banned = ([]);
        reset_duel();
        return;
    }
    win_side = (!a[0] || b[0] && beats(b, a)) ? 1 : 0;
    winner = win_side ? duelist_b : duelist_a;
    loser = win_side ? duelist_a : duelist_b;
    wname = objectp(winner) ? winner->name(1) : "贏家";
    lname = objectp(loser) ? loser->name(1) : "輸家";
    duel_say((objectp(winner) ? winner->name(1) : "對手") + "贏！");

    // 贏家拿回自己的賭金加上輸家的；押中的旁觀者由贏家從獎金一賠一賠付；
    // 押錯的旁觀者，錢輸給所押的那一方（輸家）。
    net = duel_stake;
    foreach(ob in side_order) {
        if( !objectp(ob) ) continue;
        bet = side_bets[ob];
        // 場外加賭的輸贏只有下注的人自己看到；對賭雙方只看到總數，看不到是誰（使用者指示，2026-12-19）。
        if( bet[0] == win_side ) {
            give_gold(ob, bet[1] * 2);
            net -= bet[1];
            tell_object(ob, "你押中了，從" + wname + "的獎金分得" + chinese_number(bet[1]) + "兩黃金。\n");
        } else {
            give_gold(loser, bet[1]);
            lost_side += bet[1];
            tell_object(ob, "你押錯了，" + chinese_number(bet[1]) + "兩黃金輸給了" + lname + "。\n");
        }
    }
    give_gold(winner, duel_stake + net);
    if( objectp(winner) )
        tell_object(winner, "你贏了" + chinese_number(duel_stake) + "兩黃金"
            + (net < duel_stake ? "，場外押中的看官從你的獎金分走" + chinese_number(duel_stake - net)
                + "兩，淨得" + chinese_number(net) + "兩" : "") + "。\n");
    if( objectp(loser) )
        tell_object(loser, "你輸了" + chinese_number(duel_stake) + "兩黃金"
            + (lost_side ? "，場外押錯的看官有" + chinese_number(lost_side) + "兩歸你，實際少了"
                + chinese_number(duel_stake - lost_side) + "兩" : "") + "。\n");
    broadcast(duel_names[0] + "與" + duel_names[1] + "對賭"
        + chinese_number(duel_stake) + "兩黃金，由" + duel_names[win_side] + "贏。");
    duel_banned = ([]);
    reset_duel();
}
