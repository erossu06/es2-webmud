

#include <login.h>
#include <ansi.h>
inherit ITEM;

mapping levels = ([]);

varargs int clan_line(string msg,int emote);

// 幫派身分令牌（原本叫幫派信物，是可以戴的鐵指環；2026-12-14 改成單純的物品，使用者指示）。
// 2026-12-06 擴充（設計見 docs/CLAN_HALL.md）：
//   ●只由巫師以 clanset 發放、回收；不在線上的人等上線時套用（/daemon/misc/clan_d.c）。
//   ●在雪亭驛 checkin，進入自己幫派的大門。
//   ●被殺時令牌毀掉，還陽後自動補一個。
// 檔名 2026-12-14 由 clan_symbol.c 改成 clan_mark.c；玩家存檔裡的舊路徑靠 /adm/etc/moved_paths 換成新路徑。
#define CLAN_D "/daemon/misc/clan_d"

void create()
{
    set_name("身分令牌", ({"clan mark", "mark"}));
    set_weight(1);
    if( !clonep() ) {
	set("unit", "塊");
	set("long",
	    "這是一個幫派身分的證明。\n使用方式請參照: info clan\n");
	set("no_steal", 1);
	set("no_sell", 1);
	set("no_drop",1);
	set("value", 1);
//	set("no_get", 1);
    }
    // 不預設打保留記號◎：令牌本身就不能丟、不能給、不能偷，用不著（使用者指示，2026-12-14）。
    setup();
}

int query_autoload() { return 1; }

// 名稱帶上主人的幫派名。
void refresh_name()
{
    object owner = environment();
    string clan;

    if( !owner || !stringp(clan = owner->query("clan/clan_name")) ) return;
    set_name(HIY + clan + NOR + "身分令牌", ({"clan mark", "mark"}));
}

// 上線自動載入時：先套用巫師在對方離線時做的發放或回收；已經不是幫眾就消失。
void autoload(string param)
{
    if( !CLAN_D->settle(environment()) ) {
	destruct(this_object());
	return;
    }
    refresh_name();
}

// 被殺時令牌毀掉，還陽後由 CLAN_D 補一個。
void owner_is_killed(object killer)
{
    CLAN_D->watch_revive(environment());
    destruct(this_object());
}

void init()
{
    if( this_player() == environment() ) {
	refresh_name();
	add_action("do_checkin", "checkin");
    }
    add_action("help", "help");
    add_action("info", "info");
    add_action("do_members","clans");
    add_action("do_chat", "clan");
    add_action("do_chat_emote", "clan*");
    add_action("do_clan_set", "clan_set");
    add_action("do_clan_reset", "clan_reset");
}

// 幫派成員列表的欄位（使用者指示，2026-12-16）：
//   ●等級靠右，個位數對齊。
//   ●門派（頭銜）頭尾兩字對齊：寬度取這次列出的最長頭銜，較短的在中間補全形空白，
//     例如「平　　　民」「冷梅莊　弟子」「龍圖丹派弟子」；補全形空白，網頁版換字型也對得齊。
//   ●暱稱（ccmd nick 設定，最多八個中文字）放在「」裡，欄寬固定。
#define NICK_WIDTH 16

// 畫面上佔的格數：中文（多位元組字元）算兩格，ANSI 顏色碼不佔格。
private int dwidth(string s)
{
    int w = 0, in_ansi = 0;

    foreach( string ch in explode(s, "") ) {
	if( in_ansi ) {
	    if( ch == "m" ) in_ansi = 0;
	    continue;
	}
	if( ch == "\x1b" ) {
	    in_ansi = 1;
	    continue;
	}
	w += (strlen(ch) > 1) ? 2 : 1;
    }
    return w;
}

// 補空白到 width 格：能用全形空白就用全形空白，剩一格才補半形空白。
private string fill(int width)
{
    if( width <= 0 ) return "";
    return repeat_string("　", width / 2) + repeat_string(" ", width % 2);
}

// 頭銜頭尾對齊：兩個字的在兩字中間補空白，三個字以上的補在最後兩個字之前
// （「冷梅莊　弟子」），讓第一個字與最後一個字都對齊。
private string justify_title(string title, int width)
{
    string *chs;
    int gap = width - dwidth(title), n;

    if( gap <= 0 ) return title;
    if( strsrch(title, "\x1b") != -1 ) return title + fill(gap);
    chs = explode(title, "");
    n = sizeof(chs);
    if( n < 2 ) return fill(gap / 2) + title + fill(gap - gap / 2);
    if( n == 2 ) return chs[0] + fill(gap) + chs[1];
    return implode(chs[0..n-3], "") + fill(gap) + implode(chs[n-2..n-1], "");
}

private string member_title(object ob)
{
    string title = ob->query("title");
    return stringp(title) && title != "" ? title : "平民";
}

private string member_nick(object ob)
{
    // 用 CLAN_D 整理過、照網頁版的寬度計算，夾了網頁版寬度不一的符號就當沒有暱稱（2026-12-19）。
    string nick = CLAN_D->clean_nick(ob->query("clan/nick"));
    int w;

    if( !nick || nick == "" || nick == "無"
    || (w = CLAN_D->nick_width(nick)) > NICK_WIDTH )
	return "　無　" + fill(NICK_WIDTH - 2);
    return "「" + nick + "」" + fill(NICK_WIDTH - w);
}

int do_members()
{
    object *usr, me;
    string line, color;
    int i, tw;
    me = this_player();
    usr = users();
	
    if( !me->query("clan/clan_name") ) {
	log_file("CLAN", sprintf("[%s] destruct symbol of %s(%s)\n",
            ctime(time()), me->name(), me->query("id")));
 	destruct(this_object());
    }

    usr = filter_array( usr, "filter_clan", this_object() );
    usr = filter_array( usr, (: wiz_level($1) <= wiz_level($(me)) || $1->visible($(me)) :) );
    usr = sort_array( usr, "sort_usrs", this_object() );
    if( !sizeof(usr) ) {
	write("似乎沒有任何幫派成員在線上....。\n");
	return 1;
    }

    tw = 4;
    foreach( object ob in usr )
	if( dwidth(member_title(ob)) > tw ) tw = dwidth(member_title(ob));

    i = sizeof(usr);
    write("目前共有 " + i + " 位幫派成員連線中:\n"
"========================================================================\n");
    while(i--) {
	switch( usr[i]->query("clan/clan_level") ) {
	case 3: color = HIY; break;
	case 2: color = HIG; break;
	default: color = ""; break;
	}
	line = sprintf("%s【%s】%s[%2d %s]  %s  %s(%s)\n",
	    color, usr[i]->query("clan/rank"), color == "" ? "" : NOR,
	    usr[i]->query("level"),
	    justify_title(member_title(usr[i]), tw),
	    member_nick(usr[i]),
	    usr[i]->name(), capitalize(usr[i]->query("id")) );
	write(line);
    }

    return 1;
}

int sort_usrs(object u1, object u2)
{
    return (int)levels[u1] - (int)levels[u2] ;
}

int filter_clan(object ob)
{        
    object me = this_player();
    if( ob->query("clan/clan_name") == me->query("clan/clan_name") ) {
	return 1;
    }
    return 0;
}

int do_chat(string arg)
{
    if( !arg ) return notify_fail("你想對其它的幫派成員說什麼﹖\n");
    return clan_line(arg);
}

int do_chat_emote(string arg)
{
    object me = this_player();
    string verb, args, msg;

    if( !arg ) return notify_fail("你想對其它的幫派成員說什麼﹖\n");

    if ( sscanf(arg,"%s %s",verb,args) != 2 ) {
	verb = arg;
	args = "";
    }

    msg = EMOTE_D->do_emote(this_player(),verb,args,1);
    return clan_line(msg,1);
}

int do_checkin(string arg)
{
    return CLAN_D->do_checkin(this_player(), arg);
}

int info(string arg)
{
    object me = this_player();

    if( arg != "clan" ) return 0;

    if( !me->query("clan/clan_name") ) {
	log_file("CLAN", sprintf("[%s] destruct symbol of %s(%s)\n",
	    ctime(time()), me->name(), me->query("id")));
	destruct(this_object());
    }

    tell_object(me, "
    幫派提供下列用途:
    clans	可以看線上有那些幫派的成員
    clan	幫派專用頻道
    checkin	可在雪亭驛使用﹐進入幫派大門\n");
    return 1;
}

varargs int clan_line(string msg,int emote)
{
    object *usr, me;
    int i, tmp;

    me = this_player();

    if(!msg) return notify_fail("你要對本幫派的同伴說什麼﹖\n");

    if( me->query_temp("pending/hidden") ) {
	tmp = me->query_temp("pending/hidden");
	me->delete_temp("pending/hidden");
    }

    usr = filter_array(users(), "filter_clan", this_object());
    if(sizeof(usr))
	for(i=0; i<sizeof(usr); i++)
  	    if (emote)
	 	message("system", HIY"【"+me->query("clan/clan_name")+"】"
		HIW+msg+"\n"NOR, usr[i]);             
            else
		message("system", HIY"【"+me->query("clan/clan_name")+"】"
		+me->name()+"("+me->query("id")+")："HIW
		+msg+"\n"NOR, usr[i]);    

    if( tmp > 0 ) {
        me->set_temp("pending/hidden", tmp); }
    return 1;
}

int do_clan_set(string arg)
{
    object me, obj;

    me = this_player();

    if( !wizardp(me) ) return notify_fail("此為巫師專用指令。\n");

    seteuid( getuid() );
    clan_line("Leaving this channel.......\n");

    if( !arg )
	me->set("clan/clan_name", "蘋果派");
    else {
	me->set("clan/clan_name", arg);
	clan_line("Join this channel now...\n");
    }
    return 1;
}

int do_clan_reset(string arg)
{
    object me, obj;
    string target;
    int elders;

    me = this_player();

    if( wiz_level(me) < 3 ) 
	return notify_fail("本功能只有大巫師級以上才能使用。\n");

    if( sscanf(arg, "%s %d", target, elders) != 2 )
	return notify_fail("指令格式: clan_reset <對象> <長老數>。\n");

    if( !obj = find_player(target) ) 
	return notify_fail("這個人不在線上。\n");

    seteuid( getuid() );
    obj->set("clan/elder", elders);
    tell_object(obj, "重新設定所屬幫派長老數為: " + elders + "。\n");

    log_file("CLAN",sprintf("[%s] %s: %s reset elder number to %d\n",
        ctime(time()), obj->query("clan/clan_name"), 
	me->query("id"), elders) );

#ifdef SAVE_USER
    obj->save();
#endif

    return 1;
}

