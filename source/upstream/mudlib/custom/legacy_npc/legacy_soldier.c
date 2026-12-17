/* 舊站官兵 NPC 共用基底（custom/legacy_npc/）。NEW（2026-12-17）
 *
 * 舊站 NPC 要掛官兵檔時，繼承這個檔案就好，不要自己同時繼承 legacy_npc 與官兵檔：
 *     inherit "/custom/legacy_npc/legacy_soldier";
 *
 * 原因：legacy_npc 帶著武人母體（F_FIGHTER），官兵檔（F_SOLDIER）也有 accept_fight、accept_kill，
 * 兩邊同時繼承時驅動程式會在編譯時跳出「inherited from both」警告（玩家走進房間就看得到）。
 * 這裡明確指定用官兵的版本，警告就不會出現；行為和原本一樣（官兵版本優先）。
 */
inherit "/custom/legacy_npc/legacy_npc";
inherit "/feature/npc/soldier.c";

int accept_fight(object ob) { return soldier::accept_fight(ob); }

void accept_kill(object ob) { soldier::accept_kill(ob); }
