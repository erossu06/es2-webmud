/* /d/chin/npc/chin_base.c — 青邪宮衛士共用基底（使用者指示，2026-12-17）。
 *
 * 青邪帶刀衛、青邪宮黑衣衛、青邪宮武士、青邪宮紅衣衛都繼承這個檔案：
 *     inherit "/d/chin/npc/chin_base";
 * 它再繼承舊站 NPC 基底（legacy_npc），所以巡邏（legacy_patrol）等原本的功能照舊。
 *
 * 青邪尋仇標記：繼承這個檔案的衛士一律帶 vendetta_mark "chin"。
 * 殺了任何一位青邪衛士，系統會在兇手身上記一筆 vendetta/chin（adm/daemons/chard.c）；
 * 之後兇手遇到任何帶同一標記的青邪衛士，對方看得見就會下殺手追殺（feature/char/attack.c 的 init()）。
 * 標記和官府記仇（authority）一樣存在角色上、不會過期，魂飛魄散才清。
 * 寫法比照官兵檔（feature/npc/soldier.c）：用全域變數的初始值設定，物件一建立、create() 執行之前就生效，
 * 衛士自己的 create() 不必呼叫 ::create()，也不必另外 set。
 */
inherit "/custom/legacy_npc/legacy_npc";

#define CHIN_MARK "chin"

private int set_chin_mark()
{
    // 基底本身載入時也會跑到這裡，有 set() 才設定。
    if( function_exists("set", this_object()) )
        this_object()->set("vendetta_mark", CHIN_MARK);
    return 1;
}

static int chin_mark_set = set_chin_mark();
