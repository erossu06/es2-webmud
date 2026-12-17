# 主動攻擊的 NPC：統一用 attitude "aggressive"

使用者指示，2026-12-17（討論串「討論軍人打死土匪給戰勳」）。

## 規則

- 會主動攻擊的 NPC，一律在 `create()` 裡寫一行 `set("attitude", "aggressive");`，不再各自在 `init()` 裡寫 `kill_ob`，
  也不再用舊站 NPC 的 `legacy_aggressive`。
- 玩家和 NPC 碰面時（任一方走進房間），`feature/char/attack.c` 的 `init()` 交給戰鬥程式
  `adm/daemons/combatd.c` 的 `start_aggressive()`：**NPC 看得見玩家就一定下殺手**。
- 原本系統版還要「NPC 的氣不比玩家少」與膽識、定力擲骰才出手，已拿掉（使用者指示，2026-12-17）。
- 不出手的情況：NPC 昏倒、已經在跟這位玩家打、在禁止戰鬥的房間、玩家斷線、玩家是鬼魂、NPC 看不見玩家（隱藏、隱形）。
- 只對玩家：NPC 遇到 NPC 不會觸發（`auto_fight()` 原本的規則）。
- 出手時有一句敘述（`aggressive_msg`），野獸也會用到，所以不寫說話。
- 記仇（vendetta）優先：玩家殺過帶記仇標記的 NPC，會先照記仇追殺處理。

## 例外

- 黃十四娘（`/d/goat/npc/huang.c`）不攻擊盜賊（不分門派，含隱教、瑯夷派；使用者指示，2026-12-17），仍在自己的 `init()` 判斷。
- 閻狂風照舊站紀錄在動手時喊一句，改寫在自己的 `kill_ob()` 裡。

## 改用系統版的 NPC

- 土匪：繼承土匪檔（F_BANDIT）就預設主動攻擊，見 `docs/BANDIT_MERIT.md`（不主動的幾位另設 peaceful）。
- 野獸：老虎（黑風山寨）、白虎（孟家）、豹（水月）、老松林的土狼與三種熊、五堂鎮野豬與大野豬。
- 其他舊站 NPC：野人酋長、寶寶村白魚、崇白虎、馬鍾聖、司馬雷，以及還沒放進地圖的幾位舊站 NPC。
