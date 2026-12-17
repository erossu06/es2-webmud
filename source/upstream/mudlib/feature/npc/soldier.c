

mixed do_chat(mixed chat);
varargs string name(int raw);
int is_fighting(object);
void kill_ob(object);
int query_level();

// 官府記仇標記（使用者指示，2026-12-17）：繼承官兵檔的 NPC 一律帶 "authority" 標記。
// 殺了帶這個標記的 NPC，系統會在兇手身上記一筆 vendetta/authority（adm/daemons/chard.c）；
// 之後兇手遇到任何帶同一標記的 NPC，對方看得見就會下殺手追殺（feature/char/attack.c 的 init()）。
// 用全域變數的初始值設定，物件一建立、create() 執行之前就生效；
// 個別 NPC 想換成別的記仇對象，可在自己的 create() 裡 set("vendetta_mark", ...) 蓋掉。
private int set_soldier_mark()
{
    // 官兵檔本身載入時（還不是 NPC）沒有 set()，跳過。
    if( function_exists("set", this_object()) )
        this_object()->set("vendetta_mark", "authority");
    return 1;
}

static int soldier_mark_set = set_soldier_mark();

int
accept_fight(object ob)
{
    switch(random(5)) {
        case 0: do_chat((: command, "shake" :));    break;
        case 1: do_chat((: command, "say 走開走開﹗" :));        break;
        case 2: do_chat((: command, "hehe" :));    break;
    }
    return 0;
}

void
accept_kill(object ob)
{
    if( is_fighting(ob) ) return;
    do_chat((: command, "say 咦﹖造反啦﹖去死吧 ..." :));
    all_inventory(environment())->soldier_assist(this_object(), ob);
}

void
soldier_assist(object alert, object ob)
{
    if( alert==this_object()
    ||    !living(this_object())
    ||    is_fighting(ob) )
        return;

    switch(random(5)) {
    case 0: do_chat((: command, "say 大膽刁民﹗竟敢公然逞兇﹗" :)); break;
    case 1: do_chat((: command, "say 反了反了﹗兄弟們﹐拿下這個匪徒﹗" :)); break;
    case 2: command("say 喂﹗你想幹什麼﹖"); break;
    case 3: command("say 來人哪﹗拿下那個可疑的傢伙﹗"); break;
    }
    kill_ob(ob);
    ob->fight_ob(this_object());
}

// 盜賊殺死官兵得黑道聲望（使用者指示，2026-12-17）：所有盜賊玩家都算，不限門派。
// 聲望 = 官兵等級 × 倍數；倍數：25 以下 1、26～30 為 2、31～35 為 3……61～65 為 9、66 以上 10。
// 由 adm/daemons/chard.c 在人物被殺時呼叫。
void
killed_by(object killer, object corpse)
{
    int lv, rate;

    if( !objectp(killer) || !userp(killer) || killer == this_object() ) return;
    if( killer->query_class() != "thief" ) return;

    lv = query_level();
    if( lv < 1 ) return;
    if( lv <= 25 ) rate = 1;
    else rate = (lv - 26) / 5 + 2;
    if( rate > 10 ) rate = 10;

    killer->gain_score("negative fame", lv * rate);
}
