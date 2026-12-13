# 新區域：亂葬崗

> 依使用者提供的 Excel（2026-11-04）與討論結果製作。
> 目錄：`source/upstream/mudlib/d/graveyard/`（房間 14、新 NPC 4 種、新物品 4 樣；另放共用的野狗），區域名稱「亂葬崗」。
> 從雪亭鎮西門（`/d/snow/wgate`）往西北（nw）進入，回程往東南（se）。

## 地圖

```
 祠堂 ┄enter 小祠／out┄ grave5 ─ grave4
                        ╱          ╲
                   grave6          grave2 ─ grave1 ─ 東南：雪亭鎮西門
                      │
                   grave9
                  ╱   │
 grave10 ─ grave8 ─ 破敗石亭 grave7
   ╲          ┆ pass 草叢（回程 north）
 西北：太乙觀   雜草叢
              │
    密林 ─ 密林 ─ 密林
```

地圖上每格間距相同；grave4 以西的房間整片位移，grave4 落在原本 grave3 的位置。
2026-12-13 在 grave6 與 grave7 之間插入 grave9，grave7 以南的房間整片往南一格；grave8 往西新增 grave10 通往太乙觀。

## 房間

| 格子 | 檔名 | 名稱 | 出口 | 指令出入 | NPC | 敘述來源 |
|---|---|---|---|---|---|---|
| P6 | `grave1` | 亂葬崗 | w N6、se 雪亭鎮西門 | — | — | 使用者原文（2026-12-13，補一字「竟成了」） |
| N6 | `grave2` | 亂葬崗 | e P6、nw J2 | — | 野狗（`/d/npc/wild_dog`，2026-12-13） | 使用者原文（2026-12-13，「一的」改「一個」） |
| J2 | `grave4` | 亂葬崗 | w H2、se N6 | — | — | 使用者原文（2026-12-13） |
| H2 | `grave5` | 亂葬崗 | sw F4、e J2 | `enter 小祠` → F2 | 青衣女郎 | 舊資料（風嘯拳法） |
| F2 | `shrine` | 祠堂 | out H2 | — | 邋遢道士 | 舊資料（風嘯拳法） |
| F4 | `grave6` | 亂葬崗 | ne H2、s F6 | — | — | 使用者原文（2026-12-13） |
| F6 | `grave9` | 亂葬崗 | n F4、s F8、sw D8 | — | — | 新增，使用者原文（2026-12-13，刪一個「的」避免標點凸出） |
| F8 | `grave7` | 破敗石亭 | n F6、w D8 | — | 老和尚、小和尚 | 使用者原文（2026-12-13，名稱改為破敗石亭） |
| D8 | `grave8` | 亂葬崗 | e F8、ne F6、w B8 | `pass 草叢` → D10 | — | 使用者原文（2026-12-13） |
| B8 | `grave10` | 亂葬崗 | e D8、nw 太乙觀觀門 | — | — | 新增，使用者原文（2026-12-13） |
| D10 | `weeds` | 雜草叢 | n D8、s D12 | — | — | 舊資料 |
| D12 | `forest` | 密林 | n D10、w B12、e F12 | — | — | 新寫 |
| B12 | `forest_w` | 密林 | e D12 | — | 吳長貴 | 新寫 |
| F12 | `forest_e` | 密林 | w D12 | — | 野人酋長、野人 ×2 | 新寫 |

- `grave2` 原在 N4（P6 往西北），使用者調整位置：先移除（2026-11-05），再放回 N6，P6 往西接 N6、N6 往西北接 L4（使用者指示，2026-11-05）。
- `grave3`（L4）移除，`grave2` 往西北直接接 `grave4`；地圖上 grave4 以西整片位移到 grave3 原位，保持每格間距相同（使用者指示，2026-11-17）。
- 祠堂以外都是戶外（`outdoors`），畫面會出現天色。
- D8（grave8）往南沒有一般出口，要 `pass 草叢`；雜草叢往北是一般出口，直接回 grave8。
- 舊資料全文引用、未改字。grave8 敘述的最後一行只有「林。」，使用者同意照原文。
- 2026-12-13 使用者提供 grave1、grave2、grave4、grave6、grave7、grave8 的新敘述與 grave9、grave10 兩間新房間；只改敘述、grave7 名稱、出入口與野狗，其他不動。
- 密林 B10、D10、F10 原設計表名為「雜草叢」，使用者改為「密林」（2026-11-04）；正好對上 D8 舊文「南邊是一處密林」。

## NPC

| NPC | 檔案 | 職業 | 程度 | 強度 | 裝備 |
|---|---|---|---|---|---|
| 邋遢道士 (Dirty taoist) | `d/graveyard/npc/dirty_taoist.c` | 道士 | 10 | C | 紫色道袍、貓眼戒指、骨灰罈 |
| 老和尚 (Old bonze) | `d/graveyard/npc/old_bonze.c` | 和尚 | 20 | B | 黃銅禪杖、念珠 |
| 小和尚 (Young bonze) | `d/graveyard/npc/young_bonze.c` | 和尚 | 1 | C | 念珠 |
| 野人 (Barbarian) ×2 | `d/graveyard/npc/barbarian.c` | 武者 | 12 | B | —（膂力 20） |
| 青衣女郎 (Lady) | `d/graveyard/npc/lady.c` | 盜賊 | 5 | B | 匕首（既有） |
| 吳長貴 (Wu changuei) | `d/graveyard/npc/wu_changuei.c` | 盜賊 | 15 | B | 既有 |
| 劉乙忘玄 (Liuye) | `d/chin/npc/liuye_the_master_of_grimace.c` | 武者 | 70 | S | 九曲十彎等；2026-12-09 起搬到青邪宮 N22 坐鎮，亂葬崗不再有他 |
| 野人酋長 (Barbarian chief) | `d/graveyard/npc/barbarian_chief.c` | 武者 | 15 | A | 白骨杖；看到玩家就下殺手 |

- 野人酋長原為程度 5、C 級；使用者要求酋長比野人強，調為程度 15、A 級（2026-11-04）。
- 野人設計表沒有寫主動攻擊，所以不主動攻擊。

## 物品

| 物品 | 檔案 | 內容 |
|---|---|---|
| 貓眼戒指 (Chrysoberyl ring) | `obj/chrysoberyl_ring.c` | 戒指，定力 +1；敘述提到指環內刻「雍順」 |
| 骨灰罈 (Urn) | `obj/urn.c` | 一般物品 |
| 黃銅禪杖 (Brass zenstaff) | `obj/brass_zenstaff.c` | 以禪杖為基礎，重量 18840、價值 72000（各 ×1.2），慧根 +1、守勢等級 +5；照禪杖一樣擲隨機附加屬性 |
| 念珠 (Rosary) | `obj/rosary.c` | 項鍊，悟性 +1，重量 20，價值 1200 |

「雍順」與骨灰罈是風嘯拳法任務的線索（2026-11-05）：邋遢道士喝酒會醉倒，醉倒時可以搜身，也可以殺了他拾取。任務流程見 `docs/martial_arts/共通_風嘯拳法.md`。

## 驗證

- 實際開機，從雪亭鎮西門走完全部房間與兩個指令出入，`look` 看過每間的排版，沒有標點凸出；
  看過各 NPC 與新物品；紀錄檔沒有程式錯誤。
- 測試：`tests/test_area_graveyard.py`（出口、指令出入、NPC 擺放、物品數值、敘述排版、網頁地圖）。
- 網頁地圖（`web/world_static_map.json`）與天朝圖鑑（`tools/build_codex.py` 的 `MAP_POS`）依設計表格位加入。
