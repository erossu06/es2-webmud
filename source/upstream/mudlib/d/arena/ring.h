// /d/arena/ring.h — 擂台 16 格共用：候戰時不准動手、台上不能離開遊戲、被打倒不會死。
// 比武流程見 /daemon/misc/arena_d.c；免死掛鉤在 std/race/humanoid.c（使用者同意，2026-12-19）。

#define ARENA_D "/daemon/misc/arena_d"

void ring_setup()
{
    // 候戰中（第一位報名後的 60 tick）台上不准動手；開打後由 arena_d 拿掉。
    if( ARENA_D->query_no_fight() ) set("no_fight", 1);
}

void init()
{
    ::init();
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
