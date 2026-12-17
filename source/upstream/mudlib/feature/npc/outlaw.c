// outlaw.c — 土匪檔（使用者指示，2026-12-17）。
//
// 土匪、山賊、盜賊這類匪徒 NPC 一律繼承這個檔，讓殺死他們的軍人得到戰場功勳。
// 只管戰場功勳，不管反應（切磋、被殺時說什麼），所以要放在 F_FIGHTER 或舊站 legacy_npc 後面一起繼承：
//     inherit F_FIGHTER;
//     inherit "/feature/npc/outlaw.c";
// （/feature/npc/bandit.c 是另一個舊的反應模組，給市井無賴這類 NPC 用，與這個檔無關。）
//
// 戰場功勳 = 土匪等級 × 倍數；倍數：25 以下 1、26～30 為 2、31～35 為 3……61～65 為 9、66 以上 10，
// 與官兵檔（/feature/npc/soldier.c）給盜賊黑道聲望的公式相同。
// 土匪檔取代了原本逐隻手動設定的 set("bounty", ([ "military service": N ]))，土匪身上不要再設，否則會發兩次。
// 只有軍人拿得到戰場功勳（feature/char/score.c 的 gain_score() 會擋掉其他職業），這裡不另外判斷職業。
// 由 adm/daemons/chard.c 在人物被殺時呼叫 killed_by()。設計見 docs/BANDIT_MERIT.md。

int query_level();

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
