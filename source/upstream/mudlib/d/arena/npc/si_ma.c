// /d/arena/npc/si_ma.c — 擂台助理 司馬牙將（Si-ma the Assistant），在武威營擂台小看台管戰績名冊。
// 舊站人物（es2tips〈自動擂台比武〉）；英文姓照李家村司馬強 si-ma（使用者同意，2026-12-19）。
// 問他戰績：說出自己的場次、勝場、勝率，並給看勝率排行前十（打滿十場才上榜）。
// 戰績規則：每打飛一人算一勝、也算一場；被打飛只記一場（使用者指示，2026-12-19）。

#include <npc.h>
#include <ansi.h>

inherit F_SOLDIER;

#define ARENA_D "/daemon/misc/arena_d"

void create()
{
    seteuid(getuid());
    set_name("司馬牙將", ({ "si-ma assistant", "si-ma", "assistant" }));
    set("title", "擂台助理");
    set_race("human");
    set_class("soldier");
    set_level(35);
    set("gender", "male");
    set("age", 28);
    set("long", "司馬牙將是張副將的副手，懷裡揣著一本厚厚的名冊，誰在擂台上打了幾場、贏了幾場，他都一筆一筆記得清清楚楚。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 翻開名冊，提筆在上頭添了幾個字。" :),
        (: command, "say 想知道自己的戰績，問本將一聲便是。" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/npc/obj/helmet")->wear();
    carry_object("/d/npc/obj/leather_armor")->wear();
    carry_object("/d/npc/obj/clothboot")->wear();
}

int accept_fight() { return 0; }

private string rate_str(int bouts, int wins)
{
    int r = ARENA_D->query_rate(bouts, wins);

    if( r < 0 ) return "-";
    return sprintf("%d.%d%%", r / 10, r % 10);
}

private void show_top(object who)
{
    mixed *top = ARENA_D->query_top();
    string msg;
    int i;

    msg = HIY "武威營擂台勝率排行" NOR "（打滿" + chinese_number(ARENA_D->query_rank_min())
        + "場才上榜）\n";
    if( !sizeof(top) ) {
        tell_object(who, msg + "　 名冊上還沒有人打滿場數。\n");
        return;
    }
    msg += "  名次  " + cjk_align("名字", 6, 16) + "    場次    勝場    勝率\n";
    for( i = 0; i < sizeof(top); i++ ) {
        string name = top[i][1] + "(" + capitalize(top[i][0]) + ")";
        msg += sprintf("  %4d  %s  %6d  %6d  %6s\n", i + 1, cjk_align(name, 6, 16), top[i][2], top[i][3],
            rate_str(top[i][2], top[i][3]));
    }
    tell_object(who, msg);
}

void accept_inquiry(object who, string key)
{
    int bouts, wins;

    if( member_array(key, ({ "戰績", "勝率", "排行", "名冊", "勝場", "場次" })) == -1 ) {
        command("say 本將只管擂台的名冊，想知道戰績就問一聲。");
        return;
    }
    bouts = who->query("arena/bouts");
    wins = who->query("arena/wins");
    if( bouts < 1 )
        command("say " + who->name() + "，名冊上還沒有你的名字，上台打過一場再來問吧。");
    else
        command("say " + who->name() + "在擂台上比過" + chinese_number(bouts) + "場，勝了"
            + chinese_number(wins) + "場，勝率" + rate_str(bouts, wins) + "。");
    command("emote 翻開名冊，把勝率排行指給" + who->name() + "看。");
    show_top(who);
}
