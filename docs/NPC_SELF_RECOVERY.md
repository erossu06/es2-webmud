# NPC 恢復丹藥：共用機制

使用者指示（2026-12-05 統一規則；2026-12-08 改成共用機制）。程式在 `source/upstream/mudlib/std/char/npc.c`。

## 怎麼用

NPC 的 `create()` 裡，`setup()` 之後：

```c
set_recovery(4);                                  // 帶四顆丹藥（每次重生重新計算）
set("recovery_msg", HIG "$N…\n" NOR);             // 選填：專屬敘述，要自己帶顏色與換行
```

不設 `recovery_msg` 就用通用敘述：亮綠色（HIG）、前後各空一行：
「$N急忙自懷中掏出一把丹藥，匆匆服下。」

## 規則

- 精、氣、神、HP 任一項低於上限的 **10%**，或已被打到 0（系統標記耗盡、重傷）時服丹。
- 服丹：四項全部補滿、傷害力（`apply/damage`）**+20**（2026-12-11 由 +50 下修）、丹藥減 1、清掉耗盡記號。
- **不論是否戰鬥**。
- **在系統處理昏倒、死亡之前先服丹**（`heart_beat()` 先檢查，再呼叫 `::heart_beat()`）：
  精氣神被打到 0 時系統只停在 0 並標記耗盡，要到該 NPC 下一個心跳才昏倒（HP 則死亡）；
  先清記號就不會昏倒、死亡。丹藥用完後照常昏倒、死亡。
- 玩家不適用；沒設丹藥的 NPC 每個心跳只多一次 `recovery_left > 0` 的判斷。
- NPC 設計時只要決定丹藥數量與是否要專屬敘述，不必再寫恢復程式。

## 現有 NPC

| NPC | 檔案 | 丹藥 | 敘述 |
|---|---|---|---|
| 余鐵山 | `d/snowkeep/npc/yu_tieshan.c` | 4 | 專屬（吞丹） |
| 梅影風 | `d/swaylan/lunmay/npc/may_yin_fong.c` | 4 | 專屬（九轉冰心丹） |
| 柳東蘆 | `d/qiaoyin/npc/liuh_don_lu.c` | 4 | 專屬（封山真氣） |
| 柳葉（亂葬崗老和尚） | `d/graveyard/npc/liuye_the_master_of_grimace.c` | 6 | 專屬（噴血） |
| 武道通 | `d/qiaoyin_east/npc/wu_dauton.c` | 1 | 專屬（刺針） |
| 余蘭兼毅 | `d/snowkeep/npc/yu_lan_jian_yi.c` | 2 | 專屬（催谷天邪神功） |
| 駱易 | `d/swaylan/buxuan/npc/ro_yi.c` | 4 | 通用 |
| 東方孤冥 | `d/fengcheng/npc/dong_fang_gu_ming.c` | 4 | 通用 |
| 恨無敵 | `d/snow/npc/vicch.c` | 1 | 通用（第二次傷重時消失，見 `docs/NPC_VICCH.md`） |

## 備註

- 柳葉原本「受傷當下先預判」的特例拿掉了，共用機制已涵蓋（被打到 0 會在下個心跳前補滿）。
- 武道通的刺針敘述原本會帶出手上針的名字，改為固定寫「蜂尾針」。
- 同一個心跳內如果在 NPC 的心跳之前被連續打到 0，會停在 0 等補滿，不會再多受傷。
