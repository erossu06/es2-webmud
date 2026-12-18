// class_rank.h
//
// 職業 rank 稱號的共用部分（設計見 docs/RANK_TITLES.md）。
// 各職業程式要自己寫 judge_rank(ob)，傳回 ({ 稱號, 加成 mapping })；
// 加成的鍵是 apply/ 底下的名稱（attack、defense、wis、cor…）。

#include <ansi.h>

#define RANK_REFRESH        30          // 重新判定的間隔（秒）

mixed *judge_rank(object ob);

// 換上新的加成：先扣掉之前掛上的，再加新的。
private void swap_rank_apply(object ob, mapping bonus)
{
    mapping old;
    string k;

    old = ob->query_temp("rank_apply");
    if( mapp(old) )
        foreach( k in keys(old) ) ob->add_temp("apply/" + k, -old[k]);
    if( !mapp(bonus) || !sizeof(bonus) ) {
        ob->delete_temp("rank_apply");
        return;
    }
    foreach( k in keys(bonus) ) ob->add_temp("apply/" + k, bonus[k]);
    ob->set_temp("rank_apply", copy(bonus));
}

// 重新判定稱號；base 是職業的基本稱號。force 為 0 時，間隔未到就沿用上次的結果。
varargs string refresh_rank(object ob, string base, int force)
{
    mixed *r;
    string old;

    if( !objectp(ob) || !userp(ob) ) return base;
    if( !force && ob->query_temp("rank_checked") + RANK_REFRESH > time()
    &&  stringp(ob->query("rank/title")) )
        return ob->query("rank/title");
    ob->set_temp("rank_checked", time());

    r = judge_rank(ob);
    swap_rank_apply(ob, r[1]);

    old = ob->query("rank/title");
    if( old != r[0] ) {
        ob->set("rank/title", r[0]);
        if( stringp(old) && r[0] != base )
            tell_object(ob, HIY "江湖上開始有人稱你為「" + r[0] + "」了。\n" NOR);
    }
    return r[0];
}
