// /d/lee/wroad5.c — 上山小路（李家村事件「野羊山山賊洗劫李家村」，設計見 docs/LEE_BANDIT_RAID.md）。
// NEW（新增房間，非原始 ES2 資料）。村口大門以西，野羊山探子躲在暗處等人接頭。
// 平時房間裡沒有探子；聽了李嘯天交代的玩家走進來（劫掠沒在進行），探子才跳出來（使用者指示，2026-12-13）。

inherit ROOM;

#define RAID_D  "/daemon/misc/lee_raid_d"
#define SCOUT   "/d/lee/npc/bandit_scout"

void create()
{
    set("short", "上山小路");
    set("long", @LONG
離開李家村的木門﹐小路沿著山腳彎進林子裡﹐村口一帶的石徑還算平整乾淨﹐再往前走﹐路面便漸漸爬滿野草﹐腳印也稀了。道旁的灌木叢密得不見底﹐枝葉間偶爾傳來細碎的聲響﹐教人總覺得暗處有雙眼睛正盯著自己。
LONG
    );
    set("exits", ([
        "east" : __DIR__"gate_w"
    ]));
    setup();
    set("map/area", "李家村");
}

void init()
{
    object who = this_player();

    ::init();
    if( !userp(who) || !who->query_temp("lee_raid/ok") ) return;
    // 等玩家先看完房間（這時還空無一人），一秒後探子才從暗處跳出來。
    call_out("summon_scout", 1, who);
}

void summon_scout(object who)
{
    object scout;

    if( !objectp(who) || environment(who) != this_object() ) return;
    if( !who->query_temp("lee_raid/ok") ) return;
    if( RAID_D->query_state() != 0 ) return;              // 劫掠已經開了
    if( present("bandit scout", this_object()) ) return;  // 探子已經出來了
    scout = new(SCOUT);
    if( !scout->move(this_object()) ) {
        destruct(scout);
        return;
    }
    scout->greet(who);
}
