#include <ansi.h>
#include <class_rank.h>

inherit F_DBASE;

// Player stat setters require the class daemon to have its own effective uid.
static void create() { seteuid(getuid()); }

// ===== rank 稱號（設計見 docs/RANK_TITLES.md，使用者定案，2026-12-18）=====
// 天師道與茅山共用同一套稱號。判定從高到低，符合第一個就停。

// 依性別取稱號：男性用前者，女性用後者。
private string by_gender(object ob, string male, string female)
{
    return ob->query("gender") == "female" ? female : male;
}

// 劍術（基本劍術技能）與幻劍術都達到 lv。
private int sword_both(object ob, int lv)
{
    return ob->query_skill("sword", 1) >= lv
        && ob->query_skill("virtual sword", 1) >= lv;
}

// 茅山三觀（幻霧、隱風、靈雲）弟子。
private int is_maoshan(object ob)
{
    string f = ob->query("custom_faction");
    return stringp(f) && strsrch(f, "mao-shan.") == 0;
}

mixed *judge_rank(object ob)
{
    int lv, magic, spell, fame, kills, mastery;

    lv    = ob->query_level();
    magic = ob->query_score("magic");           // 法術修為
    spell = ob->query_score("spell mastery");   // 咒術道行
    fame  = ob->query_score("reputation");      // 聲望
    kills = ob->query_score("kills");           // 殺業
    mastery = ob->query_score("magic mastery"); // 法術道行

    // 頂級稱號（照舊站條件）
    if( lv >= 50 && magic >= 1500000 && ob->query_score("combat") >= 700000
    &&  kills >= 30000 )
        return ({ by_gender(ob, "混世魔王", "魔女"), ([ "wis": 6 ]) });
    if( lv >= 50 && magic >= 1500000 && spell >= 250000 && fame >= 100000
    &&  kills < 5000 )
        return ({ by_gender(ob, "天師", "九天玄女"), ([ "int": 6 ]) });
    if( lv >= 50 && magic >= 300000 && fame >= 100000 && kills < 500 )
        return ({ "道君", ([ "spi": 6 ]) });

    // 第二段
    if( lv >= 30 && magic >= 100000 && spell >= 100000 && sword_both(ob, 160) )
        return ({ "劍君", ([ "cor": 3, "wis": 1 ]) });
    if( lv >= 30 && magic >= 100000 && spell >= 50000 && fame >= 50000 )
        return ({ "謫仙", ([ "wis": 2 ]) });
    // 茅山專屬（使用者定案，2026-12-18）
    if( is_maoshan(ob) && lv >= 30 && magic >= 100000 && spell >= 50000 && mastery >= 50000 )
        return ({ "符籙師", ([ "spi": 2 ]) });
    if( lv >= 30 && magic >= 100000 && spell >= 50000 )
        return ({ by_gender(ob, "仙師", "仙姑"), ([ "wis": 1 ]) });

    // 第一段
    if( magic >= 50000 && spell >= 50000 && ob->query_score("weapon mastery") >= 50000
    &&  ob->query_skill("sword", 1) > 150 )
        return ({ "劍修", ([]) });
    if( is_maoshan(ob) && magic >= 50000 && spell >= 50000 && mastery >= 50000 )
        return ({ "符師", ([]) });
    if( magic >= 50000 && spell >= 10000 )
        return ({ by_gender(ob, "道長", "道姑"), ([]) });

    return ({ "道士", ([]) });
}

string query_rank(object ob, string politeness)
{
    if( !politeness ) return refresh_rank(ob, "道士");
    switch(politeness) {
    case "self": return "貧道";
    case "respectful": return "道長";
    default: return "道士";
    }
}

// 登入時重新判定，把加成掛回去（暫存值登出就沒了）。
void setup(object ob)
{
    refresh_rank(ob, "道士", 1);
}

// Race 基數 as a percentage (100 = human baseline), read from the race
// daemon's "commoner_score_base"; only scales character level-up thresholds.
private int race_coef(object ob)
{
    int coef;
    coef = RACE_D(ob->query_race())->query("commoner_score_base");
    return coef > 0 ? coef : 100;
}

// cur_lv is the level being left; thresholds target cur_lv + 1.
void set_next_target(object ob, int cur_lv)
{
    int lv, n, coef;

    if( cur_lv < 1 ) cur_lv = 1;
    lv = cur_lv + 1;
    n = lv - 1;
    coef = race_coef(ob);

    ob->set_target_score("survive", n*n*100 * coef / 100);
    ob->set_target_score("magic", n*n*150 * coef / 100);
    ob->set_target_score("spell mastery",
        lv > 10 ? (lv-10)*(lv-10)*100 * coef / 100 : 0);
    ob->set_target_score("combat",
        lv > 11 ? (lv-11)*(lv-11)*100 * coef / 100 : 0);
}

void initialize(object ob)
{
    set_next_target(ob, ob->query_level());
}

void advance_level(object ob)
{
    int gin_gain, kee_gain, sen_gain;

    gin_gain = ob->query_attr("dex") / 4 + random(3) - 1;
    kee_gain = ob->query_attr("con") / 4 + random(3) - 1;
    sen_gain = ob->query_attr("spi") / 3 + random(3) - 1;

    ob->set_stat_maximum("gin", ob->query_stat_maximum("gin") + gin_gain);
    ob->set_stat_maximum("kee", ob->query_stat_maximum("kee") + kee_gain);
    ob->set_stat_maximum("sen", ob->query_stat_maximum("sen") + sen_gain);

    // advance_level() 在等級加 1 之前執行，新等級是 query_level() + 1。
    set_next_target(ob, ob->query_level() + 1);
    ob->delete_temp("rank_checked");
}