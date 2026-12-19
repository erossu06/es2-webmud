// /daemon/misc/arena_d.c — 武威營擂台（/d/arena/）的比武管理。
// NEW（使用者指示，2026-12-19；設計見 docs/AREA_ARENA.md）。
//
// 流程：
//   閒置 → 第一位玩家把五兩黃金交給張副將，開新局、全頻廣播，玩家立刻傳上擂台候戰；
//   候戰 60 tick（台上不准動手），期間繳錢的人一起上台；
//   時間到台上兩人以上就開打，只剩一人就取消、退錢、不記場次；
//   開打後被打倒（形體歸零）不會死，傳回小看台、精氣神形體回滿；斷線的人扛回小看台、精氣神剩上限十分之一；
//   台上只剩最後一人，3 tick 後送回小看台並全頻宣告勝者，再過 3 tick 接受下一場報名。
//
// 戰績：每打飛一人算一勝、也算一場；被打飛（或斷線、自行離台）只記一場。
// 玩家身上記 arena/bouts、arena/wins；排行榜另存 data/daemon/arena.o，司馬牙將查詢。
// 免死的掛鉤在 std/race/humanoid.c 的 statistic_exhausted()：房間有 arena_defeat() 就交給房間處理（使用者同意，2026-12-19）。

#include <ansi.h>

inherit F_SAVE;

#define ST_IDLE     0
#define ST_WAIT     1   // 候戰：台上不准動手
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

static int state = ST_IDLE;
static int ticks = 0;
static object *fighters = ({});
static mapping fatigue0 = ([]);     // 上台時的疲勞（id -> 值），被打倒時還原，不因昏倒加疲勞
static object winner;

void tick();

void create()
{
    seteuid(getuid());
    restore();
    if( !mapp(board) ) board = ([]);
}

string query_save_file() { return DATA_DIR + "daemon/arena"; }

int query_state() { return state; }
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

// 擂台房間載入時問一下：候戰中台上不准動手。
int query_no_fight() { return state == ST_WAIT; }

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

private void set_rings_no_fight(int flag)
{
    foreach(string r in RINGS) {
        object room = find_object(RING_DIR + r);
        if( !room ) continue;
        if( flag ) room->set("no_fight", 1);
        else room->delete("no_fight");
    }
}

private void start_ticking()
{
    remove_call_out("tick");
    call_out("tick", 2);
}

// ------------------------------------------------------------------
// 戰績
// ------------------------------------------------------------------

private void add_record(object ob, int win)
{
    string id;

    if( !objectp(ob) || !userp(ob) ) return;
    id = ob->query("id");
    ob->add("arena/bouts", 1);
    if( win ) ob->add("arena/wins", 1);
    board[id] = ({ ob->query("name"), ob->query("arena/bouts"), ob->query("arena/wins") });
    save();
}

// 勝率（千分比），沒打過回 -1。
int query_rate(int bouts, int wins)
{
    if( bouts < 1 ) return -1;
    return wins * 1000 / bouts;
}

private int sort_rank(string a, string b)
{
    int ra = query_rate(board[a][1], board[a][2]), rb = query_rate(board[b][1], board[b][2]);

    if( ra != rb ) return rb - ra;
    if( board[a][2] != board[b][2] ) return board[b][2] - board[a][2];
    return strcmp(a, b);
}

// 排行前十：({ ({ id, 名字, 場次, 勝場 }), ... })
mixed *query_top()
{
    string *ids;
    mixed *out = ({});

    ids = filter_array(keys(board), (: arrayp(board[$1]) && board[$1][1] >= RANK_MIN :));
    ids = sort_array(ids, (: sort_rank :));
    if( sizeof(ids) > RANK_SIZE ) ids = ids[0..RANK_SIZE-1];
    foreach(string id in ids)
        out += ({ ({ id, board[id][0], board[id][1], board[id][2] }) });
    return out;
}

int query_rank_min() { return RANK_MIN; }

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
    if( state == ST_FIGHT || state == ST_END )
        return "fighting";
    if( state == ST_COOL ) return "cooling";
    if( is_fighter(who) ) return "joined";
    return 0;
}

int join(object who)
{
    string room;

    if( query_join_block(who) ) return 0;

    if( state == ST_IDLE ) {
        state = ST_WAIT;
        ticks = WAIT_TICKS;
        fighters = ({});
        fatigue0 = ([]);
        winner = 0;
        set_rings_no_fight(1);
        broadcast("武威營擂台開局了！" + who_str(who)
            + "已經登上擂台候戰，有意較量的好手請速往喬陰東郊的擂台小看台報名！");
        start_ticking();
    }

    fighters += ({ who });
    fatigue0[who->query("id")] = who->query_stat_current("fatigue");

    room = RING_DIR + RINGS[random(sizeof(RINGS))];
    message_vision("兩名小兵領著$N走下看台，從擂台邊的小門送上了擂台。\n", who);
    if( who->is_busy() ) who->start_busy(0);
    who->move(room);
    message("vision", who->name() + "被小兵領上了擂台。\n", environment(who), who);
    return 1;
}

// ------------------------------------------------------------------
// 擂台上被打倒（形體歸零）：由擂台房間的 arena_defeat() 轉過來。
// 回傳 1 表示已經處理，不會真的死。
// ------------------------------------------------------------------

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
        broadcast(who_str(ob) + "在武威營擂台上被" + who_str(killer) + "打飛出場！");
    } else
        broadcast(who_str(ob) + "在武威營擂台上落敗出場！");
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
            if( state == ST_WAIT ) {
                to_stand(f, 0);
                continue;
            }
            drop_tenth(f);
            to_stand(f, "兩名小兵扛著一尊長得像" + f->name() + "的雕像走上看台，往角落一放。\n");
            add_record(f, 0);
            broadcast("一尊長得像" + who_str(f) + "的雕像被從武威營擂台上扛了下來。");
            continue;
        }
        if( !is_ring(environment(f)) ) {
            fighters -= ({ f });
            clear_feud(f);
            if( state == ST_WAIT ) continue;
            add_record(f, 0);
            broadcast(who_str(f) + "在武威營擂台上落敗出場！");
        }
    }
}

private void start_fight()
{
    state = ST_FIGHT;
    set_rings_no_fight(0);
    broadcast("武威營擂台比武開打！" + chinese_number(sizeof(fighters))
        + "位好手在台上一決高下！");
    foreach(object f in fighters)
        tell_object(f, HIR "\n台下一聲鑼響，比武開始了！\n\n" NOR);
}

private void cancel()
{
    object gold;

    foreach(object f in query_fighters()) {
        clear_feud(f);
        to_stand(f, "兩名小兵領著" + f->name() + "走下擂台。\n");
        tell_object(f, "候了半天都沒人上台，張副將讓小兵把你領下擂台，退還了報名的五兩黃金。\n");
        gold = new("/obj/money/gold");
        gold->set_amount(FEE / 10000);
        if( !gold->move(f) ) gold->move(environment(f));
    }
    fighters = ({});
    fatigue0 = ([]);
    set_rings_no_fight(0);
    state = ST_IDLE;
}

private void send_winner()
{
    if( objectp(winner) && is_ring(environment(winner)) ) {
        clear_feud(winner);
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

void tick()
{
    if( state == ST_IDLE ) return;

    switch( state ) {
    case ST_WAIT:
        check_fighters();
        if( !sizeof(fighters) ) {
            set_rings_no_fight(0);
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
    call_out("tick", 2);
}
