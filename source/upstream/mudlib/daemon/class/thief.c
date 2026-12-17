#include <ansi.h>
#include <class_level.h>

inherit F_DBASE;

// Player stat setters require the class daemon to have its own effective uid.
static void create() { seteuid(getuid()); }

string query_rank(object ob, string politeness)
{
    if (!politeness) return "盜賊";

    switch (politeness) {
        case "self":
            return "小的";
        case "respectful":
            return "好漢";
        case "rude":
        default:
            return "小賊";
    }
}

// 升級門檻（x 種族基數）：江湖歷練 (lv-1)^2x100、實戰經驗 (lv-10)^2x100（升 11 級起）、
// 偷盜伎倆 (lv-1)^2x100、黑道聲望 (lv-10)^2x100（升 11 級起才需要；使用者指示，2026-12-17）。
// 偷窺能力 (lv-1)^2x50 照升級試算表寫好，但目前遊戲裡還沒有累積偷窺能力的途徑，
// 使用者指示暫不列入升級需求（2026-12-17），等有途徑再打開。
void set_next_target(object ob, int cur_lv)
{
    int lv, coef;

    if (cur_lv < 1) cur_lv = 1;
    lv = cur_lv + 1;
    coef = race_coef(ob);

    ob->set_target_score("survive", sq_from(lv, 1) * 100 * coef / 100);
    ob->set_target_score("combat", sq_from(lv, 10) * 100 * coef / 100);
    ob->set_target_score("thievery", sq_from(lv, 1) * 100 * coef / 100);
    ob->set_target_score("negative fame", sq_from(lv, 10) * 100 * coef / 100);
    // ob->set_target_score("peek ability", sq_from(lv, 1) * 50 * coef / 100);
}

void initialize(object ob)
{
    set_next_target(ob, ob->query_level());
}

void advance_level(object ob)
{
    grow_stats(ob, 2, 4, 8);
    // advance_level() 在等級加 1 之前執行，新等級是 query_level() + 1。
    set_next_target(ob, ob->query_level() + 1);
}
