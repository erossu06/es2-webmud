// /cmds/wiz/pker.c — 開啟或關閉玩家型 PK NPC（例如恨無敵 vicch）。
// 設計見 docs/NPC_VICCH.md（使用者指定，2026-12-19）；開關由 /daemon/misc/pker_d.c 管理。

#define PKER_D "/daemon/misc/pker_d"

inherit F_CLEAN_UP;

private void show_list(object me)
{
    string str = "玩家型 PK NPC：\n";
    object ob, env;
    mapping p;

    foreach( string id in PKER_D->query_pkers() ) {
        p = PKER_D->query_pker(id);
        ob = PKER_D->query_alive(id);
        str += sprintf("  %-8s %-8s %-4s %s\n", id, p["name"],
            PKER_D->query_enabled(id) ? "開啟" : "關閉",
            objectp(ob) && objectp(env = environment(ob))
                ? "在 " + file_name(env) : "目前不在世上");
    }
    write(str);
}

int main(object me, string arg)
{
    string id, flag;
    string *ids;

    seteuid(getuid());
    if( !arg || arg == "list" ) {
        show_list(me);
        return 1;
    }
    if( sscanf(arg, "%s %s", id, flag) != 2 || (flag != "on" && flag != "off") )
        return notify_fail("指令格式﹕pker list 或 pker <代號>|all on|off\n");

    ids = (id == "all") ? PKER_D->query_pkers() : ({ id });
    foreach( id in ids ) {
        if( !PKER_D->set_enabled(id, flag == "on") )
            return notify_fail("沒有 " + id + " 這個玩家型 PK NPC。\n");
        write(sprintf("%s（%s）已%s。\n", PKER_D->query_pker(id)["name"], id,
            flag == "on" ? "開啟" : "關閉"));
    }
    show_list(me);
    return 1;
}

int help(object me)
{
    write(@HELP
指令格式﹕pker list
          pker <代號> on|off
          pker all on|off

開啟或關閉扮成玩家、見人就打的 PK NPC（例如恨無敵 vicch）。

pker list       列出有哪些玩家型 PK NPC、開關狀態與目前位置
                （只打 pker 也一樣）。
pker vicch off  關閉：他像玩家斷線一樣消失，之後也不再重生。
pker vicch on   開啟：馬上讓他登場，不等重生時間，之後照常重生。
pker all off    全部關閉（all on 全部開啟）。

開關會記下來，遊戲重開後仍然有效。
HELP
    );
    return 1;
}
