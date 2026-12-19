// /daemon/misc/arena_d.c — 武威營擂台（/d/arena/）的比武管理。
// NEW（使用者指示，2026-12-19；設計見 docs/AREA_ARENA.md）。
//
// 流程：
//   閒置 → 第一位玩家把五兩黃金交給張副將，開新局、全頻廣播，玩家留在小看台候場；
//   候場 60 tick，期間繳錢的人一起候場；
//   時間到看台上候場的人兩人以上，才一起傳上擂台（16 格各自隨機）開打；只剩一人就取消、退錢、不記場次。
//   （使用者指示，2026-12-19：給錢時在看台，開打才進場。擂台本身從不設非戰區。）
//   開打後被打倒（形體歸零）不會死，傳回小看台、精氣神形體回滿；斷線的人扛回小看台、精氣神剩上限十分之一；
//   台上只剩最後一人，3 tick 後送回小看台並全頻宣告勝者，再過 3 tick 接受下一場報名。
//
// 戰績：每打飛一人算一勝、也算一場；被打飛（或斷線、自行離台）只記一場。
// 玩家身上記 arena/bouts、arena/wins；排行與門派對戰另存 data/daemon/arena.o，小看台的榜單與司馬牙將查詢。
// 免死的掛鉤在 std/race/humanoid.c 的 statistic_exhausted()：房間有 arena_defeat() 就交給房間處理（使用者同意，2026-12-19）。

#include <ansi.h>

inherit F_SAVE;

#define ST_IDLE     0
#define ST_WAIT     1   // 候場：繳了錢的人在小看台等
#define ST_FIGHT    2   // 開打
#define ST_END      3   // 只剩一人，等 3 tick 送下台
#define ST_COOL     4   // 宣告勝者後再等 3 tick 才收下一場

#define FEE         50000   // 每場五兩黃金（文）
#define WAIT_TICKS  60
#define END_TICKS   3
#define COOL_TICKS  3
#define RANK_MIN    10      // 排行榜至少打滿幾場
#define RANK_SIZE   10

#define STAND       "/d/arena/stand"
#define RING_DIR    "/d/arena/"
#define RINGS ({ "ring11", "ring12", "ring13", "ring14", "ring21", "ring22", "ring23", "ring24", \
                 "ring31", "ring32", "ring33", "ring34", "ring41", "ring42", "ring43", "ring44" })

// 排行榜：id -> ({ 名字, 場次, 勝場 })（存檔）
mapping board = ([]);

// 門派對戰：甲榜名 -> ([ 乙榜名: ({ 場次, 勝場 }) ])，甲的角度（存檔）
mapping versus = ([]);

static int state = ST_IDLE;
static int ticks = 0;
static object *fighters = ({});
static mapping fatigue0 = ([]);     // 上台時的疲勞（id -> 值），被打倒時還原，不因昏倒加疲勞
static object winner;

void tick();
private void tick_work();
private void to_stand(object ob, string msg_stand);
private void clear_feud(object ob);
private void start_ticking();
int is_ring(object env);

void create()
{
    seteuid(getuid());
    restore();
    if( !mapp(board) ) board = ([]);
    if( !mapp(versus) ) versus = ([]);
    // 比武管理重新載入時，舊的一局已經作廢；擂台沒有出口，台上的人一律送回小看台。
    call_out("rescue_ring", 0);
}

void rescue_ring()
{
    foreach(object u in users())
        if( is_ring(environment(u)) && !wizardp(u) ) {
            clear_feud(u);
            to_stand(u, "兩名小兵領著" + u->name() + "走下擂台。\n");
            tell_object(u, "張副將傳令散場，小兵把你領下了擂台。\n");
        }
}

string query_save_file() { return DATA_DIR + "daemon/arena"; }

// 查狀態時順便看看計時有沒有在跑；萬一斷了（例如出錯）就接上，不讓一局卡住。
int query_state()
{
    if( state != ST_IDLE && find_call_out("tick") < 0 ) start_ticking();
    return state;
}
int query_fee() { return FEE; }
int query_ticks() { return ticks; }

object *query_fighters()
{
    fighters = filter_array(fighters, (: objectp :));
    return fighters;
}

int is_fighter(object ob) { return member_array(ob, query_fighters()) >= 0; }

int is_ring(object env)
{
    return objectp(env) && strsrch(base_name(env), RING_DIR + "ring") == 0;
}


private string who_str(object ob)
{
    return ob->query("name") + "(" + capitalize(ob->query("id")) + ")";
}

private object *in_game_users()
{
    return filter_array(users(), (: environment($1) :));
}

private void broadcast(string msg)
{
    message("channel:event", YEL + msg + "\n" NOR, in_game_users());
}

private void start_ticking()
{
    remove_call_out("tick");
    call_out("tick", 2);
}

// ------------------------------------------------------------------
// 戰績與榜單
// ------------------------------------------------------------------
// 小看台兩側的榜單（使用者指示，2026-12-19）：
//   演武榜：全體勝率前十；職業榜（武者榜…）、門派榜（冷梅榜…）、種族榜（人類榜…）：各自勝率前十；
//   門派榜另記該門派對上其他門派的勝率最高前三、最低前三（只算真的打飛人的場次）。
// 排行的人物資料存在 board：id -> ({ 名字, 場次, 勝場, 職業, 門派, 種族 })，每次記場次時更新。

#define CLASS_BOARDS ([ "武者榜": "fighter", "道士榜": "taoist", "盜賊榜": "thief", "書生榜": "scholar", \
    "方士榜": "alchemist", "軍人榜": "soldier", "和尚榜": "monk", "平民榜": "commoner" ])
#define CLASS_ORDER ({ "武者榜", "道士榜", "盜賊榜", "書生榜", "方士榜", "軍人榜", "和尚榜", "平民榜" })

#define RACE_BOARDS ([ "人類榜": "human", "阿修羅榜": "ashura", "夜叉榜": "yaksa", "巫首榜": "malik", \
    "刑天榜": "headless", "雨師妾榜": "rainner", "無腸榜": "woochan", "釘靈榜": "dingling", \
    "焦僥榜": "jiaojao", "厭火榜": "yenhold", "黑齒榜": "blackteeth", "人類族榜": "avatar" ])
#define RACE_ORDER ({ "人類榜", "阿修羅榜", "夜叉榜", "巫首榜", "刑天榜", "雨師妾榜", "無腸榜", \
    "釘靈榜", "焦僥榜", "厭火榜", "黑齒榜", "人類族榜" })

// 門派榜：榜名 -> ({ 門派名稱, 門派代碼… })（龍圖丹派新舊兩個代碼併在一起）。
#define FACTION_BOARDS ([ \
    "冷梅榜": ({ "冷梅莊", "fighter.lunmay" }), "虎刀榜": ({ "虎刀門", "fighter.tiger" }), \
    "封山榜": ({ "封山派", "fighter.fonxan" }), "哭笑榜": ({ "哭笑門", "fighter.huge" }), \
    "雪吟榜": ({ "雪吟莊", "fighter.snow" }), "古劍榜": ({ "古劍派", "fighter.au-chan" }), \
    "玄天榜": ({ "玄天派", "scholar.sky" }), "步玄榜": ({ "步玄派", "scholar.myst" }), \
    "瑯夷榜": ({ "瑯夷派", "thief.longye" }), "隱教榜": ({ "隱教", "thief.yin" }), \
    "朱衣榜": ({ "朱衣派", "taoist.fire" }), "素衣榜": ({ "素衣派", "taoist.freeze" }), \
    "玄衣榜": ({ "玄衣派", "taoist.storm" }), "紫衣榜": ({ "紫衣派", "taoist.thunder" }), \
    "幻霧榜": ({ "幻霧觀", "mao-shan.fog" }), "隱風榜": ({ "隱風觀", "mao-shan.wind" }), \
    "靈雲榜": ({ "靈雲觀", "mao-shan.cloud" }), "武陀榜": ({ "武陀灸堂", "alchemist.wu" }), \
    "龍圖榜": ({ "龍圖丹派", "alchemist.dragon", "alchemist.longtu" }), \
    "振武榜": ({ "振武軍營", "soldier.ber" }), "武威榜": ({ "武威軍營", "soldier.wuwei" }) ])
#define FACTION_ORDER ({ "冷梅榜", "虎刀榜", "封山榜", "哭笑榜", "雪吟榜", "古劍榜", "玄天榜", "步玄榜", \
    "瑯夷榜", "隱教榜", "朱衣榜", "素衣榜", "玄衣榜", "紫衣榜", "幻霧榜", "隱風榜", "靈雲榜", \
    "武陀榜", "龍圖榜", "振武榜", "武威榜" })

#define MATCH_SHOW  3

// 門派代碼 -> 門派榜名；沒有門派回 0。
string faction_board(string code)
{
    mapping fb = FACTION_BOARDS;

    if( !stringp(code) ) return 0;
    foreach(string name, string *v in fb)
        if( member_array(code, v[1..]) >= 0 ) return name;
    return 0;
}

private void add_record(object ob, int win)
{
    string id;

    if( !objectp(ob) || !userp(ob) ) return;
    id = ob->query("id");
    ob->add("arena/bouts", 1);
    if( win ) ob->add("arena/wins", 1);
    board[id] = ({ ob->query("name"), ob->query("arena/bouts"), ob->query("arena/wins"),
        ob->query_class(), ob->query("custom_faction"), ob->query_race() });
    save();
}

// 打飛一人：兩邊都有門派、而且不同門派，才記門派對戰。
private void add_versus(object winner_ob, object loser_ob)
{
    string a = faction_board(winner_ob->query("custom_faction"));
    string b = faction_board(loser_ob->query("custom_faction"));

    if( !a || !b || a == b ) return;
    if( !mapp(versus[a]) ) versus[a] = ([]);
    if( !mapp(versus[b]) ) versus[b] = ([]);
    if( !arrayp(versus[a][b]) ) versus[a][b] = ({ 0, 0 });
    if( !arrayp(versus[b][a]) ) versus[b][a] = ({ 0, 0 });
    versus[a][b][0]++;
    versus[a][b][1]++;
    versus[b][a][0]++;
    save();
}

// 勝率（千分比），沒打過回 -1。
int query_rate(int bouts, int wins)
{
    if( bouts < 1 ) return -1;
    return wins * 1000 / bouts;
}

string rate_str(int bouts, int wins)
{
    int r = query_rate(bouts, wins);

    if( r < 0 ) return "-";
    return sprintf("%d.%d%%", r / 10, r % 10);
}

private int sort_rank(string a, string b)
{
    int ra = query_rate(board[a][1], board[a][2]), rb = query_rate(board[b][1], board[b][2]);

    if( ra != rb ) return rb - ra;
    if( board[a][2] != board[b][2] ) return board[b][2] - board[a][2];
    return strcmp(a, b);
}

// 排行前十：({ ({ id, 名字, 場次, 勝場 }), ... })。
// field 3 職業、4 門派代碼、5 種族；value 是要比對的值（門派是代碼陣列）；field 0 表示全體。
varargs mixed *query_top(int field, mixed value)
{
    string *ids;
    mixed *out = ({});

    ids = filter_array(keys(board), (: arrayp(board[$1]) && board[$1][1] >= RANK_MIN :));
    if( field )
        ids = filter_array(ids, (: sizeof(board[$1]) > $(field)
            && (arrayp($(value)) ? member_array(board[$1][$(field)], $(value)) >= 0
                                 : board[$1][$(field)] == $(value)) :));
    ids = sort_array(ids, (: sort_rank :));
    if( sizeof(ids) > RANK_SIZE ) ids = ids[0..RANK_SIZE-1];
    foreach(string id in ids)
        out += ({ ({ id, board[id][0], board[id][1], board[id][2] }) });
    return out;
}

int query_rank_min() { return RANK_MIN; }

// 排行表的文字（司馬牙將和榜單共用）。
// 排行表的文字（司馬牙將和榜單共用）。每行：名次、名字(Id)、勝率（使用者嫌長條刺眼，拿掉，2026-12-19）；
// 前三名整行比照 score 的精、氣、神配色：HIY、HIR、HIB，之後不上色（使用者指示，2026-12-19）。
string top_text(string title, mixed *top)
{
    string msg = HIY + title + NOR "（打滿" + chinese_number(RANK_MIN) + "場才上榜）\n";
    string *colors = ({ HIY, HIR, HIB });

    if( !sizeof(top) ) return msg + "  榜上還沒有人打滿場數。\n";
    for( int i = 0; i < sizeof(top); i++ ) {
        // 名字欄全形 5 格＋半形 14 格，勝率靠右 6 格。
        string line = sprintf(" %2d  %s %6s", i + 1,
            cjk_align(top[i][1] + "(" + capitalize(top[i][0]) + ")", 5, 14),
            rate_str(top[i][2], top[i][3]));
        msg += (i < sizeof(colors) ? colors[i] + line + NOR : line) + "\n";
    }
    return msg;
}

private int sort_versus(mixed *a, mixed *b)
{
    int ra = query_rate(a[1], a[2]), rb = query_rate(b[1], b[2]);

    if( ra != rb ) return rb - ra;
    if( a[1] != b[1] ) return b[1] - a[1];
    return strcmp(a[0], b[0]);
}

// 門派對戰：({ ({ 對手榜名, 場次, 勝場 }), ... })，勝率高的在前。
mixed *query_versus(string name)
{
    mixed *list = ({});

    if( !mapp(versus[name]) ) return list;
    foreach(string other, int *v in versus[name])
        list += ({ ({ other, v[0], v[1] }) });
    return sort_array(list, (: sort_versus :));
}

private string versus_lines(mixed *list)
{
    mapping fb = FACTION_BOARDS;
    string msg = "";

    foreach(mixed *v in list)
        // 門派名後面接全形空白：網頁版把「房間名＋半形空白」開頭的行當成房名（例如武陀灸堂），會誤判位置。
        msg += sprintf("    %s　%s  %6s\n", cjk_align(fb[v[0]][0], 4, 0),
            cjk_align("共 " + v[1] + " 場、勝 " + v[2] + " 場", 5, 10),
            rate_str(v[1], v[2]));
    return msg;
}

// 榜單說明（look 榜單）。
string index_text()
{
    return "看台兩側的榜單分成好幾類，上榜都得在擂台上打滿" + chinese_number(RANK_MIN) + "場：\n"
        + "  正中一張大紅榜是演武榜 (look 演武榜)，列出勝率最高的十位好手。\n"
        + "  職業榜：" + implode(CLASS_ORDER, "、") + "。\n"
        + "  門派榜：" + implode(FACTION_ORDER[0..6], "、") + "、\n"
        + "          " + implode(FACTION_ORDER[7..13], "、") + "、\n"
        + "          " + implode(FACTION_ORDER[14..], "、") + "。\n"
        + "          門派榜另記本門對上其他門派勝率最高與最低的三派。\n"
        + "  種族榜：" + implode(RACE_ORDER[0..5], "、") + "、\n"
        + "          " + implode(RACE_ORDER[6..], "、") + "。\n";
}

// 各榜的內容；不是榜名回 0。
string board_text(string name)
{
    mapping cb = CLASS_BOARDS, rb = RACE_BOARDS, fb = FACTION_BOARDS;
    mixed *list;
    string msg;

    if( name == "榜單" || name == "各種榜單" || name == "各式榜單" ) return index_text();
    if( name == "演武榜" ) return top_text("武威營擂台演武榜", query_top());
    if( cb[name] ) return top_text("武威營擂台" + name, query_top(3, cb[name]));
    if( rb[name] ) return top_text("武威營擂台" + name, query_top(5, rb[name]));
    if( !fb[name] ) return 0;

    msg = top_text("武威營擂台" + name, query_top(4, fb[name][1..]));
    list = query_versus(name);
    msg += "\n" + fb[name][0] + "對上其他門派";
    if( !sizeof(list) ) return msg + "，還沒有勝負紀錄。\n";
    msg += "勝率最高：\n" + versus_lines(list[0..MATCH_SHOW-1]);
    if( sizeof(list) > MATCH_SHOW ) {
        list = list[MATCH_SHOW..];
        if( sizeof(list) > MATCH_SHOW ) list = list[<MATCH_SHOW..];
        msg += "\n" + fb[name][0] + "對上其他門派勝率最低：\n" + versus_lines(list);
    }
    return msg;
}

// ------------------------------------------------------------------
// 人物狀態
// ------------------------------------------------------------------

// 停掉台上所有人跟這個人的仇殺。
private void clear_feud(object ob)
{
    ob->remove_all_killer();
    foreach(object f in query_fighters())
        if( f != ob ) f->remove_killer(ob);
}

// 被打倒：精氣神形體回滿，疲勞還原成上台時的樣子，清掉身上的狀態（和死亡一樣）。
private void restore_full(object ob)
{
    string id = ob->query("id");

    if( !living(ob) ) ob->revive(1);
    clear_feud(ob);
    ob->clear_condition();
    foreach(string st in ({ "gin", "kee", "sen", "HP" })) {
        int max = ob->query_stat_maximum(st);
        if( !max ) continue;
        ob->set_stat_effective(st, max);
        ob->set_stat_current(st, max);
    }
    if( !undefinedp(fatigue0[id]) && ob->query_stat_current("fatigue") > fatigue0[id] )
        ob->set_stat_current("fatigue", fatigue0[id]);
    ob->clear_statistic_flags();
}

// 斷線：精氣神降為上限的十分之一。
private void drop_tenth(object ob)
{
    foreach(string st in ({ "gin", "kee", "sen" })) {
        int max = ob->query_stat_maximum(st);
        if( !max ) continue;
        ob->set_stat_current(st, max / 10);
        if( ob->query_stat_effective(st) < max / 10 ) ob->set_stat_effective(st, max / 10);
    }
    ob->clear_statistic_flags();
}

private void to_stand(object ob, string msg_stand)
{
    object stand = load_object(STAND);

    // 忙碌中的人物搬不動（std/char.c 的 move），先停下手邊的事。
    if( ob->is_busy() ) ob->start_busy(0);
    ob->move(stand);
    ob->set_temp("last_location", STAND);
    if( msg_stand ) message("vision", msg_stand, stand, ob);
}

// ------------------------------------------------------------------
// 報名（張副將收到五兩黃金後呼叫）
// ------------------------------------------------------------------

// 現在能不能報名：0 可以；其他是不行的原因。
string query_join_block(object who)
{
    query_state();
    if( state == ST_FIGHT || state == ST_END )
        return "fighting";
    if( state == ST_COOL ) return "cooling";
    if( is_fighter(who) ) return "joined";
    return 0;
}

int join(object who)
{
    if( query_join_block(who) ) return 0;

    if( state == ST_IDLE ) {
        state = ST_WAIT;
        ticks = WAIT_TICKS;
        fighters = ({});
        fatigue0 = ([]);
        winner = 0;
        broadcast("武威營擂台開局了！" + who_str(who)
            + "已經在擂台小看台候場，有意較量的好手請速往喬陰東郊的擂台小看台報名！");
        start_ticking();
    }

    fighters += ({ who });
    tell_object(who, "張副將提筆在名冊上記下你的名號：「在看台候著，鑼聲一響就送你上台。」\n");
    message("vision", "張副將提筆在名冊上記下" + who->name() + "的名號。\n", environment(who), who);
    return 1;
}

// 開打時把候場的人送上擂台，隨機散在各格（使用者指示，2026-12-19）：
// 先洗牌，盡量一人一格，超過 16 人才有人同格。
private void send_to_ring(object who, string room)
{

    fatigue0[who->query("id")] = who->query_stat_current("fatigue");
    if( environment(who) == find_object(STAND) )
        message_vision("兩名小兵領著$N走下看台，從擂台邊的小門送上了擂台。\n", who);
    else if( environment(who) )
        message_vision("兩名武威營小兵匆匆趕到，說擂台鑼響了，不由分說把$N架走。\n", who);
    if( who->is_busy() ) who->start_busy(0);
    who->move(room);
    message("vision", who->name() + "被小兵領上了擂台。\n", environment(who), who);
}

// ------------------------------------------------------------------
// 擂台上被打倒（形體歸零）：由擂台房間的 arena_defeat() 轉過來。
// 回傳 1 表示已經處理，不會真的死。
// ------------------------------------------------------------------

// 被打出場的全頻廣播敘述（使用者指示，2026-12-19）：$K 出手的人，$V 被打出場的人。
#define KO_MSG ({ \
    "武威營擂台上，$K一招正中$V胸口，$V整個人倒飛出去，重重摔在台板上，被小兵抬下了擂台！", \
    "武威營擂台上，$V一個疏神，被$K搶進中宮，連退七八步撞斷了欄杆，就此打飛出場！", \
    "武威營擂台上，$K攻勢如潮，$V左支右絀，終於招架不住，被打得仰天跌倒，爬不起身！", \
    "武威營擂台上，$V和$K硬拚一記，只聽得一聲悶響，$V踉蹌倒地，被小兵架下了擂台！", \
})
#define LOSE_MSG ({ \
    "武威營擂台上，$V力竭倒地，再也爬不起來，被小兵抬下了擂台！", \
    "武威營擂台上，$V腳下一軟，栽倒在台板上，落敗出場！", \
})

private string knockout_msg(object ob, object killer)
{
    string msg = KO_MSG[random(sizeof(KO_MSG))];

    msg = replace_string(msg, "$K", who_str(killer));
    return replace_string(msg, "$V", who_str(ob));
}

int defeat(object ob, object killer)
{
    int counted;

    if( !objectp(ob) || !userp(ob) ) return 0;

    counted = (state == ST_FIGHT || state == ST_END) && is_fighter(ob);
    if( counted ) fighters -= ({ ob });

    restore_full(ob);
    message_vision(HIR "\n$N重重地摔倒在擂台上，再也爬不起來了……\n\n" NOR, ob);
    to_stand(ob, "兩名小兵把" + ob->name() + "從擂台上抬了下來，放在看台一角。\n");
    tell_object(ob, "你昏昏沉沉地被抬下擂台，等你回過神來，身上的傷勢已經被軍醫料理妥當。\n");

    if( !counted ) return 1;

    add_record(ob, 0);
    if( objectp(killer) && killer != ob && is_fighter(killer) ) {
        add_record(killer, 1);
        add_versus(killer, ob);
        broadcast(knockout_msg(ob, killer));
    } else
        broadcast(replace_string(LOSE_MSG[random(sizeof(LOSE_MSG))], "$V", who_str(ob)));
    return 1;
}

// ------------------------------------------------------------------
// 每 tick 檢查
// ------------------------------------------------------------------

// 斷線、離開擂台的人。
private void check_fighters()
{
    foreach(object f in query_fighters()) {
        if( !interactive(f) ) {
            fighters -= ({ f });
            clear_feud(f);
            if( state == ST_WAIT ) continue;
            drop_tenth(f);
            to_stand(f, "兩名小兵扛著一尊長得像" + f->name() + "的雕像走上看台，往角落一放。\n");
            add_record(f, 0);
            broadcast("一尊長得像" + who_str(f) + "的雕像被從武威營擂台上扛了下來。");
            continue;
        }
        // 候場時離開小看台也照樣算數，開打時不管人在哪裡都拉上台（使用者指示，2026-12-19）。
        if( state == ST_WAIT ) continue;
        if( !is_ring(environment(f)) ) {
            fighters -= ({ f });
            clear_feud(f);
            add_record(f, 0);
            broadcast("武威營擂台上，" + who_str(f) + "一個失足跌下擂台，落敗出場！");
        }
    }
}

private void start_fight()
{
    string *cells = ({});

    state = ST_FIGHT;
    foreach(object f in fighters) {
        int k;
        if( !sizeof(cells) ) cells = copy(RINGS);
        k = random(sizeof(cells));
        send_to_ring(f, RING_DIR + cells[k]);
        cells -= ({ cells[k] });
    }
    broadcast("武威營擂台比武開打！" + chinese_number(sizeof(fighters))
        + "位好手在台上一決高下！");
    foreach(object f in fighters)
        tell_object(f, HIR "\n台下一聲鑼響，比武開始了！\n\n" NOR);
}

private void cancel()
{
    object gold;

    foreach(object f in query_fighters()) {
        tell_object(f, "候了半天都沒有人來報名，張副將取消了這一局，退還了報名的五兩黃金。\n");
        gold = new("/obj/money/gold");
        gold->set_amount(FEE / 10000);
        if( !gold->move(f) ) gold->move(environment(f));
    }
    fighters = ({});
    fatigue0 = ([]);
    state = ST_IDLE;
}

private void send_winner()
{
    if( objectp(winner) && is_ring(environment(winner)) ) {
        clear_feud(winner);
        restore_full(winner);       // 勝者下台也補滿（使用者指示，2026-12-19）
        message_vision("$N在擂台上環顧四周，台上已經沒有人能和$N對陣了。\n", winner);
        to_stand(winner, "兩名小兵簇擁著" + winner->name() + "走下擂台，看台上爆出一片叫好聲。\n");
        tell_object(winner, "兩名小兵簇擁著你走下擂台，看台上爆出一片叫好聲。\n");
        broadcast("武威營擂台比武分出勝負：" + who_str(winner) + "力壓群雄，獨佔擂台！");
    } else
        broadcast("武威營擂台比武無人勝出，就此散場。");
    fighters = ({});
    fatigue0 = ([]);
    winner = 0;
}

// 每 tick 的工作包在 catch 裡，萬一出錯也不會讓這一局卡死。
void tick()
{
    mixed err;

    if( state == ST_IDLE ) return;
    err = catch(tick_work());
    if( err ) log_file("arena", ctime(time()) + " tick: " + err + "\n");
    if( state != ST_IDLE ) call_out("tick", 2);
}

private void tick_work()
{

    switch( state ) {
    case ST_WAIT:
        check_fighters();
        if( !sizeof(fighters) ) {
            state = ST_IDLE;
            return;
        }
        if( --ticks > 0 ) break;
        if( sizeof(fighters) >= 2 ) start_fight();
        else {
            cancel();
            return;
        }
        break;
    case ST_FIGHT:
        check_fighters();
        if( sizeof(fighters) <= 1 ) {
            state = ST_END;
            ticks = END_TICKS;
            winner = sizeof(fighters) ? fighters[0] : 0;
        }
        break;
    case ST_END:
        // 最後一人斷線或離台，就沒有勝者。
        check_fighters();
        if( !sizeof(fighters) ) winner = 0;
        if( --ticks > 0 ) break;
        send_winner();
        state = ST_COOL;
        ticks = COOL_TICKS;
        break;
    case ST_COOL:
        if( --ticks > 0 ) break;
        state = ST_IDLE;
        return;
    }
}
