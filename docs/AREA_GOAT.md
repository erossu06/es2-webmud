# 野羊山（d/goat/）

> 依使用者上傳的地圖試算表「野羊山.xlsx」製作（2026-12-16）。隱教師父利丰華在這裡，門派設計見
> `docs/martial_arts/隱教_門派設計.md`。房間敘述的確認稿在專案檔案 `goat/野羊山_房間敘述.md`。
> 雪亭鎮山路（`/d/snow/ngate`）往北接泥土路；山路上的官兵照舊會攔人（打倒就不攔，使用者定案）。

## 區域設定

- 所有房間 `map/area` 為「野羊山」；峭壁上的峭壁、練武場 `map/layer` 為「峭壁上」（山洞峭壁前 up 上去）。
- 寨內敘述帶出「原本大家都很散漫，最近不知得罪哪方人馬，寨裡時不時有人橫死」（使用者指示）。
- 練武場、山洞峭壁前是舊站原文，其餘新寫。

## 房間

| 房間 | 檔案 | 敘述 | 出口 | NPC／物品 |
|---|---|---|---|---|
| 泥土路 | `sroad1` | 新寫 | north→sroad2, south→/d/snow/ngate | — |
| 野羊山 | `sroad2` | 新寫 | north→gate, east→hut, south→sroad1 | — |
| 小屋 | `hut` | 新寫 | west→sroad2 | 野羊山探子×1（帶野羊山腰牌） |
| 野羊山山寨 | `gate` | 新寫 | north→path1（寨門開時）, south→sroad2 | 寨門機關 |
| 山寨 | `path1` | 新寫 | northeast→path2, south→gate | 野羊山山賊×2 |
| 山寨 | `path2` | 新寫 | north→hall, west→hut2, southwest→path1 | 野羊山毛賊×2 |
| 木屋 | `hut2` | 新寫 | north→square, east→path2, enter 小洞→closet | 野羊山山賊×2 |
| 隔間 | `closet` | 新寫 | out→hut2 | — |
| 廣場 | `square` | 新寫 | east→hall, west→wgate, south→hut2 | 野羊山毛賊×3 |
| 聚義堂 | `hall` | 新寫 | north→smithy, west→square, south→path2 | 野羊山捍匪×3 |
| 鐵匠鋪 | `smithy` | 新寫 | south→hall | 鐵匠秦老×1 |
| 寨門 | `wgate` | 新寫 | east→square, west→wpath1 | — |
| 小路 | `wpath1` | 新寫 | east→wgate, northwest→wpath2 | （黃十四娘走動） |
| 小路 | `wpath2` | 新寫 | north→cliff, southeast→wpath1 | （黃十四娘走動） |
| 山洞峭壁前 | `cliff` | 舊站敘述 | up→cliff_top, south→wpath2 | 隱教殺手黃十四娘×1 |
| 峭壁 | `cliff_top` | 新寫 | north→yard, down→cliff | （利丰華潛行） |
| 練武場 | `yard` | 舊站敘述 | south→cliff_top | 隱教聖女利丰華×1 |

## 機關與指令出入

- **寨門**（`gate`）：從外面進來 1 tick 後喊話「想進寨就把憑證亮 (show) 出來」。`show <物品>`：
  先顯示「$N舉起手上的〇〇朝著山寨揮了揮。」；是羊角刀（`/d/npc/obj/horn_blade`）或野羊山腰牌就開門（白字），
  3 tick 後關門（白字，寨內通道也看得到）；其他東西就挨一箭（紅字），扣氣 50，最多扣到氣上限的一半。
  從寨裡往南出寨門不必出示，也不會再喊話。
- **小洞**（`hut2`）：`look 小洞` 提示可以鑽進去 (enter)；`enter`、`enter 小洞` 進隔間，隔間 `out` 回來。

## NPC 與物品

| 名稱 | 檔案 | 設定 |
|---|---|---|
| 隱教聖女 利丰華 | `npc/li_fong_hwa.c` | 舊站 NPC。隱教師父；在練武場與峭壁間潛行（藏身程度 30～119，比警覺性高就看不見）；戰鬥中現身並施展無影千重、搏空之勢 |
| 隱教殺手 黃十四娘 | `npc/huang.c` | 舊站 NPC。只在山洞峭壁前、兩段小路之間走動；看到玩家就主動出手，同為隱教弟子的不出手 |
| 鐵匠 秦老（`chin lao`） | `npc/smith_chin.c` | 刑天族、武者、雪吟莊武功、65 級、S。不說話只打鐵；被出手時說「老夫避世到這山上﹐只求一口安穩飯﹐你非要這樣逼我﹖」並拿起霜墨；強行催谷再戰一次（不施展天邪虎嘯） |
| 野羊山探子 | `npc/scout.c` | 盜賊、30 級、B、20 歲，單刀、布衣，身上帶野羊山腰牌；不走動 |
| 野羊山毛賊／山賊／捍匪 | `npc/bandit_thug.c`、`fierce_bandit.c`、`rough_bandit.c` | 數值沿用李家村事件的同名山賊；不走動，看到玩家就主動出手。捍匪帶羊角刀 |
| 野羊山腰牌（`goat tally`） | `npc/obj/goat_tally.c` | 寨門信物 |
| 霜墨（`rime dark blade`） | `npc/obj/rime_blade.c` | 強度比照磨心刀；膽識 +1、傷害力 +10；不是唯一物品 |

- 羊頭刀、羊角刀改放 `/d/npc/obj/`（李家村與野羊山的山賊共用），舊路徑記在 `adm/etc/moved_paths`。
- 利丰華、黃十四娘從 `custom/legacy_npc/` 搬來；身上的舊站裝備仍在共用裝備庫（`/custom/`、`/d/npc/obj/` 等），不搬。
