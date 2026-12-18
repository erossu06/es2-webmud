#include <ansi.h>
#include <class_level.h>

inherit F_DBASE;

// Player stat setters require the class daemon to have its own effective uid.
static void create() { seteuid(getuid()); }

// ===== rank 稱號（設計見 docs/RANK_TITLES.md，使用者定案，2026-12-18）=====
//
// 第一段看學會的進階武功（不算基本技能、不看門派）哪一類兵器等級最高；
// 第二段看武術造詣；第三段依行為分俠道、狂道、武道；另有舊站的頂級稱號。
// 第三段與頂級稱號帶能力加成，以 apply/* 暫存值掛在人物身上，記在 rank_apply。

#define RANK_STAGE1         10000       // 武術造詣：第一段
#define RANK_STAGE2         300000      // 武術造詣：第二段
#define RANK_STAGE3         500000      // 武術造詣：第三段
#define RANK_REFRESH        30          // 重新判定的間隔（秒）
#define TALENT_CAP          180         // 天賦值門檻
#define TALENT_COUNT        8           // 天賦值達門檻的技能數

// 每條線的兵器類別（左手、雙握併入同一類）。匕首不開武者的線（留給盜賊）。
static string *line_order = ({ "sword", "blade", "unarmed", "staff", "pike", "axe", "hammer" });

static mapping line_usages = ([
    "sword":    ({ "sword", "secondhand sword", "twohanded sword" }),
    "blade":    ({ "blade", "secondhand blade", "twohanded blade" }),
    "unarmed":  ({ "unarmed" }),
    "staff":    ({ "staff", "secondhand staff", "twohanded staff" }),
    "pike":     ({ "pike", "twohanded pike" }),
    "axe":      ({ "axe", "secondhand axe", "twohanded axe" }),
    "hammer":   ({ "blunt", "secondhand blunt", "twohanded blunt" }),
]);

// 第一段、第二段、俠道、狂道、武道
static mapping line_titles = ([
    "sword":    ({ "劍客", "劍士",   "劍俠",   "劍邪",   "劍狂" }),
    "blade":    ({ "刀客", "快刀手", "刀王",   "刀怪",   "刀癡" }),
    "unarmed":  ({ "拳師", "拳豪",   "遊俠",   "狂拳",   "神拳" }),
    "staff":    ({ "杖師", "鐵杖",   "伏魔杖", "鬼杖",   "玄杖" }),
    "pike":     ({ "槍客", "槍師",   "豪槍",   "嘯槍",   "霸槍" }),
    "axe":      ({ "斧手", "斧師",   "蠻斧",   "惡斧",   "荒斧" }),
    "hammer":   ({ "力士", "大力士", "雷鎚",   "狂雷",   "鎚霸" }),
]);

// 能力加成：第三段約頂級稱號的三分之一。
static mapping title_apply = ([
    "劍聖":     ([ "defense": 60 ]),
    "劍魔":     ([ "attack": 60 ]),
    "刀皇":     ([ "defense": 60 ]),
    "刀鬼":     ([ "attack": 60 ]),
    "一代宗師": ([ "armor": 45 ]),
    "武林怪傑": ([ "move": 90 ]),
    "大魔頭":   ([ "damage": 25 ]),
    "煞星":     ([ "intimidate": 150 ]),
]);

static mapping path_apply = ([
    "hero":     ([ "defense": 20 ]),
    "mad":      ([ "attack": 20 ]),
    "martial":  ([ "intimidate": 50 ]),
]);

// 學會的進階武功裡，哪一類兵器等級最高；平手時維持原本的線。
string query_rank_line(object ob)
{
    mapping skills, best;
    string *names, sk, line, old, u, *tied;
    object daemon;
    int i, j, lv, top;

    skills = ob->query_skills();
    if( !mapp(skills) ) return 0;
    best = ([]);
    names = keys(skills);
    for( i = 0; i < sizeof(names); i++ ) {
        sk = names[i];
        lv = ob->query_skill(sk, 1);
        if( lv < 1 ) continue;
        daemon = SKILL_D(sk);
        if( !objectp(daemon) ) continue;
        foreach( line in line_order ) {
            if( best[line] >= lv ) continue;
            for( j = 0; j < sizeof(line_usages[line]); j++ ) {
                u = line_usages[line][j];
                // 基本技能（sword、blade…）的 valid_enable 一律傳回 0，自然不算。
                if( sk != u && daemon->valid_enable(u) ) {
                    best[line] = lv;
                    break;
                }
            }
        }
    }
    if( !sizeof(best) ) return 0;

    top = 0;
    foreach( line in line_order )
        if( best[line] > top ) top = best[line];
    tied = filter(line_order, (: $2[$1] == $3 :), best, top);
    old = ob->query("rank/line");
    if( stringp(old) && member_array(old, tied) >= 0 ) return old;
    return tied[0];
}

// 天賦值（個人技能上限）達門檻的技能數，基本技能也算。
int count_talents(object ob)
{
    mapping skills;
    string sk;
    int n;

    skills = ob->query_skills();
    if( !mapp(skills) ) return 0;
    foreach( sk in keys(skills) )
        if( ob->query_personal_skill_cap(sk) >= TALENT_CAP ) n++;
    return n;
}

// 依目前的歷練判定稱號與加成。傳回 ({ 稱號, 加成 mapping })。
mixed *judge_rank(object ob)
{
    string line, title;
    int art, good_top, evil_top, talent;

    art = ob->query_score("martial art");
    line = art >= RANK_STAGE1 ? query_rank_line(ob) : 0;

    // 頂級稱號（照舊站條件）：先看邪路，再看正路。
    evil_top = ob->query_level() >= 50
        && ob->query_score("kills") >= 20000
        && ob->query_score("mortal sin") >= 15000
        && ob->query_score("weapon mastery") >= 1500000;
    good_top = ob->query_level() >= 50
        && ob->query_score("weapon mastery") >= 1000000
        && ob->query_score("martial fame") >= 50000
        && ob->query_score("combat") >= 1000000;
    if( evil_top || good_top ) {
        if( line == "sword" ) title = evil_top ? "劍魔" : "劍聖";
        else if( line == "blade" ) title = evil_top ? "刀鬼" : "刀皇";
        else {
            talent = count_talents(ob) >= TALENT_COUNT;
            if( evil_top ) title = talent ? "煞星" : "大魔頭";
            else title = talent ? "武林怪傑" : "一代宗師";
        }
        return ({ title, title_apply[title] });
    }

    if( !line ) return ({ "武者", ([]) });
    if( art < RANK_STAGE2 ) return ({ line_titles[line][0], ([]) });
    if( art >= RANK_STAGE3 ) {
        // 殺業 3000 起走狂道；未滿 3000 再依序看俠道、武道。
        // 不看重大惡行：練背刺太容易累積（使用者指示，2026-12-18）。
        if( ob->query_score("kills") >= 3000 )
            return ({ line_titles[line][3], path_apply["mad"] });
        if( ob->query_score("martial fame") >= 10000 )
            return ({ line_titles[line][2], path_apply["hero"] });
        if( ob->query_score("martial mastery") >= 300000 && ob->query_score("kills") < 3000 )
            return ({ line_titles[line][4], path_apply["martial"] });
    }
    return ({ line_titles[line][1], ([]) });
}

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

// 重新判定稱號。force 為 0 時，間隔未到就沿用上次的結果。
varargs string refresh_rank(object ob, int force)
{
    mixed *r;
    string old, line;

    if( !objectp(ob) || !userp(ob) ) return "武者";
    if( !force && ob->query_temp("rank_checked") + RANK_REFRESH > time()
    &&  stringp(ob->query("rank/title")) )
        return ob->query("rank/title");
    ob->set_temp("rank_checked", time());

    r = judge_rank(ob);
    swap_rank_apply(ob, r[1]);

    line = ob->query_score("martial art") >= RANK_STAGE1 ? query_rank_line(ob) : 0;
    if( line ) ob->set("rank/line", line);

    old = ob->query("rank/title");
    if( old != r[0] ) {
        ob->set("rank/title", r[0]);
        if( stringp(old) && r[0] != "武者" )
            tell_object(ob, HIY "江湖上開始有人稱你為「" + r[0] + "」了。\n" NOR);
    }
    return r[0];
}

string
query_rank (object obj, string politness)
{
	if (!politness)
		return refresh_rank(obj);

	switch (politness) {
		case "self":
			return "在下";
		case "respectful":
			return "英雄";
		case "rude":
		default:
			return "傢伙";
	}
}

// 登入時重新判定，把加成掛回去（暫存值登出就沒了）。
void setup(object ob)
{
    refresh_rank(ob, 1);
}

// 升級門檻（x 種族基數）：實戰經驗 (lv-1)^2x150、武術造詣 (lv-1)^2x150、
// 武學之道 (lv-10)^2x100。cur_lv 是目前等級，門檻是下一級 cur_lv+1 的。
void set_next_target(object ob, int cur_lv)
{
    int lv, coef;

    if (cur_lv < 1) cur_lv = 1;
    lv = cur_lv + 1;
    coef = race_coef(ob);

    ob->set_target_score("combat", sq_from(lv, 1) * 150 * coef / 100);
    ob->set_target_score("martial art", sq_from(lv, 1) * 150 * coef / 100);
    ob->set_target_score("martial mastery", sq_from(lv, 10) * 100 * coef / 100);
}

void initialize(object ob)
{
    set_next_target(ob, ob->query_level());
}

void advance_level(object ob)
{
    grow_stats(ob, 4, 2, 8);
    // advance_level() 在等級加 1 之前執行，新等級是 query_level() + 1。
    set_next_target(ob, ob->query_level() + 1);
    ob->delete_temp("rank_checked");
}
