// /d/arena/stand.c — 武威營擂台：小看台。敘述：舊站（es2tips〈自動擂台比武〉），「制序」改「秩序」（使用者同意，2026-12-19）。
// 張副將收五兩黃金傳人上擂台；司馬牙將查戰績。擂台上被打倒、斷線、得勝的人都送回這裡。
// 區域文件見 docs/AREA_ARENA.md；比武流程見 /daemon/misc/arena_d.c。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小看台");
    set("long", @LONG
這兒是擂台前的看台, 前邊的木牆上貼著比武大會的規定, 一張披著虎皮的太師椅擺在正中, 乃是武威營張副將的座位, 他負責維持擂台的秩序, 若想進行比武, 和張副將提一下「比武」, 詢問相關訊息。而比武場內的比武狀況也會有小兵定時前來此處回報, 想知道比武第一手消息的人也可以待在這裏和副將一同聽取回報。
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
    replace_program(ROOM);
}
