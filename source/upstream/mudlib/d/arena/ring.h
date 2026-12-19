// /d/arena/ring.h — 擂台 16 格共用：台上不能離開遊戲、被打倒不會死。
// 擂台從不設非戰區：繳錢的人在小看台候場，開打才傳上來（使用者指示，2026-12-19）。
// 比武流程見 /daemon/misc/arena_d.c；免死掛鉤在 std/race/humanoid.c（使用者同意，2026-12-19）。

#define ARENA_D "/daemon/misc/arena_d"

void init()
{
    ::init();
    ARENA_D->query_state();     // 有人上台時順便確認比武計時沒有中斷
    add_action("do_quit", "quit");
}

int do_quit(string arg)
{
    if( wizardp(this_player()) ) return 0;
    write("擂台上勝負未分，台邊有小兵把守，你走不下台。\n");
    return 1;
}

// 形體歸零時由 std/race/humanoid.c 呼叫：交給擂台處理，回傳 1 就不會真的死。
int arena_defeat(object ob, object killer)
{
    return ARENA_D->defeat(ob, killer);
}
