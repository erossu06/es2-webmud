// bandit.c — 土匪檔（F_BANDIT，使用者指示，2026-12-17）。
//
// 土匪、山賊、盜賊這類匪徒 NPC 一律繼承這個檔：
//   1. 預設主動攻擊：看得見玩家就下殺手（attitude "aggressive"，由 adm/daemons/combatd.c 的
//      start_aggressive() 出手）。不主動攻擊的土匪在自己的 create() 裡 set("attitude", "peaceful") 蓋掉。
//      符合偷襲（backstab）條件時先偷襲，不符合才直接下殺手（見下方 aggressive_attack()）。
//   2. 殺死土匪的軍人得到戰場功勳（見下方 killed_by()）。
// 不管反應（切磋、被殺時說什麼），所以放在 F_FIGHTER 或舊站 legacy_npc 後面一起繼承：
//     inherit F_FIGHTER;
//     inherit F_BANDIT;
// 舊站 NPC（inherit legacy_npc、沒有 include <npc.h>）寫路徑：inherit "/feature/npc/bandit.c";
// （原本叫 bandit.c 的市井無賴反應模組已改名 /feature/npc/rogue.c，F_ROGUE。）
//
// 戰場功勳 = 土匪等級 × 倍數；倍數：25 以下 1、26～30 為 2、31～35 為 3……61～65 為 9、66 以上 10，
// 與官兵檔（/feature/npc/soldier.c）給盜賊黑道聲望的公式相同。
// 土匪身上不要再設 set("bounty", ([ "military service": N ]))，否則會發兩次。
// 只有軍人拿得到戰場功勳（feature/char/score.c 的 gain_score() 會擋掉其他職業），這裡不另外判斷職業。
// 由 adm/daemons/chard.c 在人物被殺時呼叫 killed_by()。設計見 docs/BANDIT_MERIT.md、docs/AGGRESSIVE_NPC.md。

int query_level();
varargs int query_skill(string skill, int raw);
varargs int is_fighting(object ob);

// 預設主動攻擊：用全域變數的初始值設定，物件一建立、create() 執行之前就生效，
// 個別土匪可在 create() 裡蓋掉（寫法同官兵檔的記仇標記）。
private int set_bandit_attitude()
{
    // 土匪檔本身載入時（還不是 NPC）沒有 set()，跳過。
    if( function_exists("set", this_object()) )
        this_object()->set("attitude", "aggressive");
    return 1;
}

static int bandit_attitude_set = set_bandit_attitude();

// 主動攻擊時先試著偷襲（使用者指示，2026-12-17）：由戰鬥程式的 start_aggressive() 呼叫。
// 會偷襲暗算（backstab 技能有練）的土匪，直接下偷襲指令；武器、疲勞、是否在戰鬥中等條件
// 一律交給偷襲指令（cmds/std/backstab.c）自己判斷，這裡不重寫一份。
// 指令開始偷襲（土匪進入忙碌）或已經動起手來就傳回 1；不符合條件、指令沒動作就傳回 0，
// 由戰鬥程式照常直接下殺手。
int
aggressive_attack(object ob)
{
    if( !objectp(ob) || query_skill("backstab", 1) < 1 ) return 0;
    if( this_object()->is_busy() || is_fighting() ) return 0;

    command("backstab " + ob->query("id"));
    return this_object()->is_busy() || is_fighting(ob);
}

void
killed_by(object killer, object corpse)
{
    int lv, rate;

    if( !objectp(killer) || !userp(killer) || killer == this_object() ) return;

    lv = query_level();
    if( lv < 1 ) return;
    if( lv <= 25 ) rate = 1;
    else rate = (lv - 26) / 5 + 2;
    if( rate > 10 ) rate = 10;

    killer->gain_score("military service", lv * rate);
}
