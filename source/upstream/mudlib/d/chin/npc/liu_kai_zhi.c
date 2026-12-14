// /d/chin/npc/liu_kai_zhi.c — 青邪宮 NPC：劉愾之（Liu kai-zhi），V44 驛馬車內。
// 有人進車廂就喝一聲，把人推回車外（V46）；正在打鬥時不推。
// 被推出去過的人（到離線為止）再闖進來，他就直接動手，不再推人（行雲舞天腳任務，使用者同意 2026-12-11）。
// 劉愾之的信任務串（使用者，2026-12-14）：身上不再帶信。劉尚民收下秦朝天的板斧後給的暫存記號
// chin/kaizhi_pass，帶著它進來的人不推也不打，道謝後寫信（/d/chin/npc/obj/letter）給他，並消除記號。
// 設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

#define LETTER "/d/chin/npc/obj/letter"
#define PASS   "chin/kaizhi_pass"
#define PAUSE  2   // 停頓 1 tick

void init()
{
    object ob = this_player();

    ::init();
    if( objectp(ob) && userp(ob) && living(this_object()) && !is_fighting() )
        call_out("push_out", 0, ob);
}

void push_out(object ob)
{
    if( !objectp(ob) || environment(ob) != environment() ) return;
    if( !living(this_object()) || is_fighting() ) return;
    if( ob->query_temp(PASS) ) {
        if( query_temp("writing_letter") ) return;
        set_temp("writing_letter", 1);
        call_out("thank", PAUSE, ob);
        return;
    }
    if( ob->query_temp("chin/kaizhi_pushed") ) {
        command("say 又是你！");
        kill_ob(ob);
        return;
    }
    ob->set_temp("chin/kaizhi_pushed", 1);
    command("say 是誰！大膽！");
    message_vision("$N一掌推在$n胸口，硬生生把$n推出了車廂。\n", this_object(), ob);
    if( !ob->move("/d/chin/v46") ) return;
    message("vision", ob->name() + "跌跌撞撞地從車廂裡退了出來。\n", environment(ob), ({ ob }));
}

private int still_here(object ob)
{
    if( objectp(ob) && environment(ob) == environment() && living(this_object()) ) return 1;
    delete_temp("writing_letter");
    return 0;
}

void thank(object ob)
{
    if( !still_here(ob) ) return;
    command("say 感謝這位" + ob->rank("respectful") + "相助，這無恥小人已叫囂多日。");
    call_out("write_letter", PAUSE, ob);
}

void write_letter(object ob)
{
    object letter;

    if( !still_here(ob) ) return;
    delete_temp("writing_letter");
    command("say 在下書寫一封信，讓" + ob->rank("respectful") + "可以給予才丐兄，才丐兄與吾乃結拜兄弟，必會教導"
        + ob->rank("respectful") + "武功。");
    letter = new(LETTER);
    message_vision("$N提筆寫好一封信，交給了$n。\n", this_object(), ob);
    if( !letter->move(ob) ) {
        letter->move(environment());
        tell_object(ob, "你身上拿不下了，信落在了地上。\n");
    }
    ob->delete_temp(PASS);
}

void create()
{
    seteuid(getuid());
    set_name("劉愾之", ({ "liu kai-zhi", "liu", "kai-zhi" }));
    set_race("human");
    set_class("fighter");
    set_level(20);
    set("gender", "male");
    set("age", 50);
    set("long", "一個風塵僕僕的中年人，縮在驛馬車的車廂一角，懷裡緊緊護著什麼東西，聽見一點聲響便警覺地抬起頭來。看他的神色，像是一路上吃了不少苦頭。\n");
    set_power("B");
    setup();
    carry_object("/obj/area/obj/cloth")->wear();   // 布衣（設計表的 umber_robe 不存在，先穿布衣）
}
