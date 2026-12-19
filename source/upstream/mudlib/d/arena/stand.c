// /d/arena/stand.c — 武威營擂台：小看台。敘述：舊站（es2tips〈自動擂台比武〉），「制序」改「秩序」（使用者同意，2026-12-19）。
// 補寫一句看台兩側的榜單（使用者確認，2026-12-19）。
// 張副將收五兩黃金傳人上擂台；司馬牙將查戰績。擂台上被打倒、斷線、得勝的人都送回這裡。
// 區域文件見 docs/AREA_ARENA.md；比武流程見 /daemon/misc/arena_d.c。

#include <room.h>

inherit ROOM;

#define ARENA_D "/daemon/misc/arena_d"

void create()
{
    set("short", "小看台");
    set("long", @LONG
這兒是擂台前的看台, 前邊的木牆上貼著比武大會的規定, 一張披著虎皮的太師椅擺在正中, 乃是武威營張副將的座位, 他負責維持擂台的秩序, 若想進行比武, 和張副將提一下「比武」, 詢問相關訊息。而比武場內的比武狀況也會有小兵定時前來此處回報, 想知道比武第一手消息的人也可以待在這裏和副將一同聽取回報。看台兩側的木板上貼滿了琳琅滿目的各式榜單，紅紙黑字，密密麻麻寫著歷來擂台好手的名號與戰績。
LONG
    );
    set("exits", ([
        "northdown" : __DIR__"slope",
    ]));
    set("objects", ([
        __DIR__"npc/chang" : 1,
        __DIR__"npc/si_ma" : 1,
    ]));
    set("detail/規定", "木牆上貼著比武大會的規定：每場比武繳交五兩黃金，由張副將安排上台；台上不論生死，被打倒的人由小兵抬下台醫治，最後留在台上的人就是勝者。");
    set("no_fight", 1);
    set("map/area", "武威擂台");
    setup();
}

// 榜單（使用者指示，2026-12-19）：look 榜單、演武榜、武者榜、冷梅榜、人類榜……
// 內容是排行表，不經過房間細節的自動換行，直接照 arena_d 排好的樣子顯示。
varargs int do_look(object me, string arg)
{
    string text;

    if( arg && stringp(text = ARENA_D->board_text(arg)) ) {
        message_vision("$N湊到看台邊，抬頭看著" + (arg == "榜單" ? "榜單" : "牆上的" + arg) + "。\n", me);
        tell_object(me, text);
        return 1;
    }
    return ::do_look(me, arg);
}
