// /cmds/arch/clanset.c — 巫師發放、回收幫派身分令牌（arch 以上）。
// 設計見 docs/CLAN_HALL.md（使用者指示，2026-12-06）。
//
//   clanset <玩家ID> <幫派名稱>   發放：把對方編進該幫派、給他幫派信物（幫派要先設立）。
//   clanset <玩家ID> none         回收：除去對方的幫籍、收回信物。
//   clanset -l                    列出目前的幫派。
//   clanset -c <幫派名稱>         設立新幫派（以前打錯名稱會自動建一個，改成要另外設立；使用者指示，2026-12-09）。
//   clanset -d <幫派名稱>         解散幫派：先問一次確定，再拆房間、刪佈告欄留言、除去所有幫眾的幫籍。
//
// 對方不在線上也可以：發放或回收先記在 /daemon/misc/clan_d.c，並在他的存檔裡放一枚會自動載入的信物，
// 等他上線、信物載入時才套用。

#include <ansi.h>
#include <login.h>
#include <command.h>

inherit F_CLEAN_UP;

#define CLAN_D   "/daemon/misc/clan_d"
#define SYMBOL   "/obj/clan_mark"

private int valid_clan_name(string name)
{
    if( strlen(name) > 24 ) return 0;
    foreach(string bad in ({ " ", ":", ",", "\"", "\\", "\n" }))
        if( strsrch(name, bad) >= 0 ) return 0;
    return 1;
}

// 在離線玩家的存檔裡，確認自動載入清單裡有一枚幫派信物。
// 存檔的 autoload 那一行是 save_object 的格式：autoload ({"/obj/a","/obj/b:參數",})
private int ensure_offline_symbol(string id)
{
    string file, text, *lines, *list;
    int i, found;

    file = user_data(id);
    if( !stringp(text = read_file(file)) ) return 0;
    // 存檔不能有空行（restore_object 會判為格式錯誤）。
    lines = filter(explode(text, "\n"), (: $1 != "" :));
    for(i = 0; i < sizeof(lines); i++) {
        if( lines[i][0..8] != "autoload " ) continue;
        found = 1;
        list = restore_variable(lines[i][9..]);
        if( !pointerp(list) ) list = ({});
        // 舊檔名 /obj/clan_symbol 的也算（MOVED_PATH_D 換成新路徑再比）。
        if( sizeof(filter(list, (: MOVED_PATH_D->resolve(explode($1 + ":", ":")[0]) == SYMBOL :))) )
            return 1;
        lines[i] = "autoload " + save_variable(list + ({ SYMBOL }));
        break;
    }
    if( !found ) lines += ({ "autoload " + save_variable(({ SYMBOL })) });
    return write_file(file, implode(lines, "\n") + "\n", 1);
}

private string clan_list()
{
    string *list = CLAN_D->query_clans();

    return sizeof(list) ? implode(list, "、") : "（還沒有任何幫派）";
}

// 解散前的確認。
private void confirm_dissolve(string answer, object me, string name)
{
    int idx;

    if( !objectp(me) ) return;
    if( !stringp(answer) || (answer != "y" && answer != "yes") ) {
        write("取消解散" + name + "。\n");
        return;
    }
    if( !CLAN_D->is_clan(name) ) {
        write("沒有" + name + "這個幫派。\n");
        return;
    }
    seteuid(getuid());
    if( !(idx = CLAN_D->dissolve_clan(name)) ) {
        write("解散" + name + "失敗。\n");
        return;
    }
    write_file("/obj/CLAN", sprintf("[%s] %s 由巫師 %s 解散\n",
        ctime(time()), name, geteuid(me)));
    log_file("CLAN", sprintf("[%s] clanset -d %s (clan_%d) by %s\n",
        ctime(time()), name, idx, geteuid(me)));
    write("已解散" + name + "。目前的幫派有﹕" + clan_list() + "\n");
}

int main(object me, string arg)
{
    string id, name, old;
    object who, ob;

    SECURED_ARCH_COMMAND;

    seteuid(getuid());

    if( arg == "-l" ) {
        write("目前的幫派有﹕" + clan_list() + "\n");
        return 1;
    }
    if( stringp(arg) && sscanf(arg, "-c %s", name) == 1 ) {
        if( name == "none" || !valid_clan_name(name) )
            return notify_fail("幫派名稱太長﹐或含有空白、冒號、逗號、引號這類符號。\n");
        if( CLAN_D->is_clan(name) )
            return notify_fail("已經有" + name + "這個幫派了。\n");
        CLAN_D->register_clan(name);
        write_file("/obj/CLAN", sprintf("[%s] %s 由巫師 %s 設立\n",
            ctime(time()), name, geteuid(this_player(1))));
        log_file("CLAN", sprintf("[%s] clanset -c %s by %s\n", ctime(time()), name,
            geteuid(this_player(1))));
        write("新設立幫派﹕" + name + "。\n");
        return 1;
    }
    if( stringp(arg) && sscanf(arg, "-d %s", name) == 1 ) {
        if( !CLAN_D->is_clan(name) )
            return notify_fail("沒有" + name + "這個幫派。目前的幫派有﹕" + clan_list() + "\n");
        write(HIR "解散" + name + "會拆掉它的幫派房間（裡面的人送回雪亭鎮廣場、地上的東西一併消失）、"
            "刪除佈告欄的留言﹐並除去所有幫眾的幫籍（離線的等上線時除去）。\n" NOR
            "確定要解散" + name + "嗎﹖(y/n) ");
        input_to("confirm_dissolve", me, name);
        return 1;
    }

    if( !arg || sscanf(arg, "%s %s", id, name) != 2 )
        return notify_fail("指令格式﹕clanset <玩家ID> <幫派名稱>　或　clanset <玩家ID> none\n"
            "          clanset -l　　clanset -c <幫派名稱>　　clanset -d <幫派名稱>\n");
    id = lower_case(id);
    if( name != "none" && !CLAN_D->is_clan(name) )
        return notify_fail("沒有" + name + "這個幫派。要新設立請先下 clanset -c " + name
            + "。\n目前的幫派有﹕" + clan_list() + "\n");

    // ---- 對方在線上 ----
    if( objectp(who = find_player(id)) ) {
        old = who->query("clan/clan_name");
        if( name == "none" ) {
            if( !stringp(old) ) return notify_fail(who->name(1) + "並不屬於任何幫派。\n");
            CLAN_D->grant(who, "none");
            while( objectp(ob = present("clan mark", who)) ) destruct(ob);
            tell_object(who, HIY "你被除去了" + old + "的幫籍﹐那塊身分令牌也已收回。\n" NOR);
            write("已回收" + who->name(1) + "(" + id + ")的" + old + "幫籍與身分令牌。\n");
        } else {
            CLAN_D->grant(who, name);
            if( !present("clan mark", who) ) {
                ob = new(SYMBOL);
                ob->move(who);
            }
            if( objectp(ob = present("clan mark", who)) ) ob->refresh_name();
            tell_object(who, HIY "你收到一塊" + name + "的身分令牌﹐從此便是" + name + "的一員了。\n" NOR);
            write("已將" + who->name(1) + "(" + id + ")編入" + name
                + (stringp(old) && old != name ? "（原屬" + old + "）" : "") + "。\n");
        }
#ifdef SAVE_USER
        who->save();
#endif
    }
    // ---- 對方不在線上 ----
    else {
        if( file_size(user_data(id)) <= 0 )
            return notify_fail("沒有 " + id + " 這位玩家。\n");
        if( !ensure_offline_symbol(id) )
            return notify_fail("讀寫 " + id + " 的存檔失敗。\n");
        CLAN_D->set_pending(id, name);
        if( name == "none" )
            write(id + " 不在線上﹐等他上線時回收幫籍與身分令牌。\n");
        else
            write(id + " 不在線上﹐等他上線時編入" + name + "並取得身分令牌。\n");
    }

    log_file("CLAN", sprintf("[%s] clanset %s %s by %s%s\n", ctime(time()), id, name,
        geteuid(this_player(1)), objectp(who) ? "" : " (offline)"));
    return 1;
}

int help(object me)
{
    write(@HELP
指令格式﹕clanset <玩家ID> <幫派名稱>
          clanset <玩家ID> none
          clanset -l
          clanset -c <幫派名稱>
          clanset -d <幫派名稱>

設立、解散幫派﹐發放或回收幫派身分令牌（arch 以上可用）。

  clanset <玩家ID> <幫派名稱>
      把對方編入該幫派（一般幫眾）﹐並給他一塊身分令牌。幫派要先用
      clanset -c 設立﹐名稱打錯不會另外建立新幫派。之後持有令牌的人可以在
      雪亭驛用 checkin 進入本幫的幫派大門。對方原本屬於別的幫派時﹐直接
      改到新幫派。
  clanset <玩家ID> none
      除去對方的幫籍﹐收回身分令牌。
HELP
    );
    write(@HELP
  clanset -l
      列出目前的幫派。
  clanset -c <幫派名稱>
      設立新幫派。
  clanset -d <幫派名稱>
      解散幫派﹐會先問一次確定。解散後﹕幫派房間拆掉﹐裡面的人送回雪亭鎮
      廣場﹐地上的東西一併消失﹔佈告欄的留言刪除﹔線上的幫眾立刻除籍、收回
      令牌﹐離線的幫眾等上線時除籍。其他幫派的佈告欄不受影響。

對方不在線上也可以下﹕會在他下次上線時生效。
巫師在雪亭驛可用 checkin <幫派名稱> 進入任一幫派的幫派大門。
HELP
    );
    return 1;
}
