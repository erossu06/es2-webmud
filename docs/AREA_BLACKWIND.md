# 黑風山寨（d/blackwind/）

> 依使用者上傳的舊站遊玩紀錄（黑風山寨.txt）與兩份天雷鎚法解謎紀錄製作（2026-12-12～13）。
> 預覽與整理過程見專案檔案 `blackwind/preview.html`。
> 2026-12-13 使用者決定：整張圖一起做，從喬陰東郊的林間道（`/d/qiaoyin_east/fork`）往 northeast 接進來；
> 奉茶亭、山坡道、林間道就是原本的喬陰城外、山路、岔路口（見 `AREA_QIAOYIN_EAST.md`）。

## 區域

- 黑森林：小徑、湖邊森林、迷宮森林、往張霸山谷的新路線，以及預覽裡原本畫成虛線的森林格。
- 黑風山：鄉間小路到山頂小徑，茶棚、雜草堆。
- 黑風寨：寨門內的黑風道、老榕道、大廳、廂房、庭院、地牢，以及張霸所在的山谷中。
- 地下：地道、地下通道、地牢（`map/layer` 地下）。

## 房間

| 房間 | 檔案 | 區域 | 敘述 | 出口 | NPC／物品 |
|---|---|---|---|---|---|
| 老榕道 | `banyan1` | 黑風寨 | 舊站敘述 | south→wind_road2, north→banyan2, east→weapon_room, west→kitchen | bandit_thief×3 |
| 武器室 | `weapon_room` | 黑風寨 | 舊站敘述 | west→banyan1, up→attic | hsiao_chu_san×1 |
| 閣樓 | `attic` | 黑風寨（二樓） | 新寫 | down→weapon_room | wife_hsiao×1 |
| 山寨伙房 | `kitchen` | 黑風寨 | 新寫 | east→banyan1 | wang_pin×1 |
| 老榕道 | `banyan2` | 黑風寨 | 舊站敘述 | south→banyan1 | bandit_rough×1, bandit_guard×2 |
| 林間空地 | `clearing` | 黑森林 | 舊站敘述 | north→knoll | — |
| 鄉間小路 | `country_road` | 黑風山 | 舊站敘述 | southeast→dirt_path, north→foothill | — |
| 庭院 | `courtyard` | 黑風寨 | 舊站敘述 | south→east_corridor, north→stone_steps | stone_buddha×1 |
| 泥土小徑 | `dirt_path` | 黑風山 | 舊站敘述 | southwest→maze4, northwest→country_road | green_snake×2 |
| 地牢 | `dungeon` | 黑風寨 | 舊站敘述 | south→passage | sen_chun×1 |
| 廂房 | `east_chamber` | 黑風寨 | 舊站敘述 | west→east_corridor | — |
| 東側廂道 | `east_corridor` | 黑風寨 | 舊站敘述 | north→courtyard, southwest→side_yard | — |
| 山腳下 | `foothill` | 黑風山 | 舊站敘述 | south→country_road, north→forest_path, enter→tea_shed | waiter×1 |
| 森林 | `forest` | 黑風山 | 舊站敘述 | south→forest_path, north→hill_road, east→mist_wood2 | wild_tiger×1 |
| 森林中 | `forest_e1` | 黑森林 | 新寫 | south→swamp_n, north→forest_e2 | — |
| 森林中 | `forest_e2` | 黑森林 | 新寫 | south→forest_e1, north→forest_e3 | — |
| 森林中 | `forest_e3` | 黑森林 | 新寫 | south→forest_e2, northwest→rock_pile | — |
| 森林小徑 | `forest_path` | 黑風山 | 舊站敘述 | south→foothill, north→forest, east→mist_wood1 | yellow_sparrow×3, rabbit×1 |
| 森林中 | `forest_w0` | 黑森林 | 新寫 | east→forest_w1 | — |
| 森林中 | `forest_w1` | 黑森林 | 舊站敘述 | north→swamp, east→forest_w2, west→forest_w0 | — |
| 森林中 | `forest_w2` | 黑森林 | 舊站敘述 | west→forest_w1, south→trail | marmot×4 |
| 黑風寨大廳 | `great_hall` | 黑風寨 | 舊站敘述 | out→banyan2 | yen_kuang_phon×1, hall_guard×4 |
| 小山路 | `hill_road` | 黑風山 | 舊站敘述 | south→forest, northup→up_path | — |
| 小丘陵 | `knoll` | 黑森林 | 舊站敘述 | east→lake_forest3, south→clearing | wild_goat×4 |
| 森林中 | `lake_forest1` | 黑森林 | 舊站敘述 | north→maze1, south→lakeside_e, west→lakeside_nw, southeast→lake_forest2 | bandit_rough×1 |
| 森林中 | `lake_forest2` | 黑森林 | 舊站敘述 | west→lakeside_e, northwest→lake_forest1, south→lake_forest3, north→maze_s | wild_horse×4 |
| 森林中 | `lake_forest3` | 黑森林 | 舊站敘述 | north→lake_forest2, west→knoll | — |
| 湖畔 | `lakeside_e` | 黑森林 | 舊站敘述 | north→lake_forest1, northwest→lakeside_nw, east→lake_forest2 | buffalo×3 |
| 湖畔 | `lakeside_nw` | 黑森林 | 舊站敘述 | east→lake_forest1, southeast→lakeside_e, west→swamp | deer×4 |
| 森林中 | `maze1` | 黑森林 | 舊站敘述 | east→maze2, south→lake_forest1, west→maze_w | — |
| 森林中 | `maze2` | 黑森林 | 舊站敘述 | west→maze1, east→maze3, south→maze_s | — |
| 森林中 | `maze3` | 黑森林 | 舊站敘述 | west→maze2, north→maze4, east→maze_e, south→maze_s2 | — |
| 森林中 | `maze4` | 黑森林 | 舊站敘述 | south→maze3, northeast→dirt_path, southeast→maze_e | — |
| 森林中 | `maze_e` | 黑森林 | 舊站迷宮森林敘述 | west→maze3, northwest→maze4 | — |
| 森林中 | `maze_s` | 黑森林 | 新寫 | north→maze2, south→lake_forest2 | — |
| 森林中 | `maze_s2` | 黑森林 | 舊站迷宮森林敘述 | north→maze3 | — |
| 森林中 | `maze_w` | 黑森林 | 舊站迷宮森林敘述 | east→maze1 | — |
| 半山腰 | `mid_slope` | 黑風山 | 舊站敘述 | westdown→up_path, northup→summit | — |
| 森林 | `mist_wood1` | 黑風山 | 新寫 | west→forest_path | wild_boar×4 |
| 森林 | `mist_wood2` | 黑風山 | 新寫 | west→forest | — |
| 地下通道 | `passage` | 黑風寨 | 舊站敘述 | north→dungeon, southwest→tunnel | guan_pai×1 |
| 亂石堆 | `rock_pile` | 黑森林 | 新寫 | southeast→forest_e3 | — |
| 偏院 | `side_yard` | 黑風寨 | 新寫 | southwest→banyan2, northeast→east_corridor | — |
| 小石屋 | `stone_steps` | 黑風寨 | 新寫 | south→courtyard, down→tunnel | — |
| 山頂 | `summit` | 黑風山 | 舊站敘述 | southdown→mid_slope, north→summit_path | bandit_rough×1 |
| 山頂小徑 | `summit_path` | 黑風山 | 舊站敘述 | south→summit, enter→wind_road1 | — |
| 沼澤 | `swamp` | 黑森林 | 舊站敘述 | east→lakeside_nw, south→forest_w1, north→swamp_n | wild_duck×4 |
| 森林中 | `swamp_n` | 黑森林 | 新寫 | south→swamp, north→forest_e1 | macaque×4 |
| 茶棚 | `tea_shed` | 黑風山 | 新寫 | out→foothill | — |
| 小徑 | `trail` | 黑森林 | 舊站敘述 | north→forest_w2, southwest→fork | — |
| 地道 | `tunnel` | 黑風寨 | 新寫 | up→stone_steps, northeast→passage | — |
| 上山小徑 | `up_path` | 黑風山 | 舊站敘述 | southdown→hill_road, eastup→mid_slope | — |
| 山谷中 | `valley` | 黑風寨 | 使用者提供的舊站敘述（「燒的」改「燒得」） | down→rock_pile | chang_ba×1, bandit×2 |
| 雜草堆 | `weed_pile` | 黑風山 | 舊站敘述 | east→foothill | injured_man×1 |
| 廂房 | `west_chamber` | 黑風寨 | 舊站敘述 | east→east_corridor | — |
| 黑風道 | `wind_road1` | 黑風寨 | 舊站敘述 | out→summit_path, north→wind_road2 | chi_pai×1, bandit×3 |
| 黑風道 | `wind_road2` | 黑風寨 | 舊站敘述 | south→wind_road1, north→banyan1 | — |

## 走法與機關

- 林間道 `northeast` → 小徑 → `north` 森林中 → `west` 森林中 → `north` 沼澤 → `north` 沼澤北邊 → `north`、`north`、`north`、`northwest` 到亂石堆（2026-12-14 使用者改：原本從小徑北邊的森林中往 east、north、north、northwest，地圖會疊到湖畔與道觀）；`climb 石堆` 翻進山谷中，山谷中 `down` 回亂石堆（使用者指示，2026-12-13）。
- 山腳下 `enter` 茶棚、`pass 雜草`（或芒草）進雜草堆，雜草堆 `east` 回山腳下；山頂小徑 `enter` 寨門進黑風道。寨門是一道門（`out`），季佩看到有人進來就把它關上，玩家可以自己 `open`。
- 黑風道（二）`move 紅石獅子`：老榕道（二）的 `northeast` 暗門打開（到偏院），房間重置時關上。
- 老榕道（二）`enter 大廳` 進黑風寨大廳（不列在出口上）；大廳 `out` 回老榕道。
- 東側廂道：`push`（或 `move`、`touch`）麒麟油燈進東廂房、青龍油燈進西廂房；鳳凰油燈推不動（作用不明，先只能看）。
- 東廂房：玩家一走進來，李洪雲就從床簾後跳出來動手；身上帶石鑰匙。房間重置後才會再躲回床簾後。
- 西廂房：`look 盆栽`、`roll 枝幹`，黃金寶盒從牆邊移出來；`open box` 拿到印鑑（不用鑰匙）。
- 庭院 `north` 是上鎖的石門（石鑰匙開），進小石屋 `down` 地道，再 `northeast` 到地下通道。
- 地下通道 `north` 是上鎖的地牢鐵門（受傷漢子給的鐵鑰匙開）。石門、鐵門從裡面不用鑰匙也打得開。
- 雜草堆：把武魁龍轉（`/d/npc/obj/dragon_pill`）交給受傷漢子，他說完探子的經過，交出鐵鑰匙後往深山離開。
- 地牢：把印鑑交給神將，他道謝、鞠躬，傳授天雷鎚法（`daemon/skill/thunder_hammer.c`，見 `martial_arts/共通_天雷鎚法.md`），然後逃出地牢。

## NPC

| NPC | 檔案 | 設定 |
|---|---|---|
| 黑風寨五頭目 張霸 | `npc/chang_ba.c`（由 `custom/legacy_npc/` 搬來） | 強度 S、等級 67、瘋虎刀法與瘋虎功 200、膽識 45、力量 40、根骨 60、精 1500、氣 2000、吃三次藥；見到玩家就催動瘋虎強盛勢並動手；唯一的虎紋刀，被拿走時改拿龍紋斬馬刀；被玩家打死時留遺言（CYN）後自刎，掉出紅字「張霸的人頭」（`npc/obj/chang_ba_head.c`）；身上另帶一把指南劍（不裝備） |
| 黑風寨四頭目 閻狂風 | `npc/yen_kuang_phon.c`（搬來） | 舊站 NPC，封山派武者、等級 60、強度 A，精與氣比同級 A 級多 500；主動攻擊，動手時喊「臭小子！讓你見識俺爐火純青的劍法吧！哈哈哈...」 |
| 山寨總管 李洪雲 | `npc/lee_hon_yun.c`（搬來） | 舊站 NPC，由東廂房叫出來；頭銜照紀錄改「山寨總管」；帶石鑰匙 |
| 武術教頭 蕭秋山 | `npc/hsiao_chu_san.c`（由 `custom/legacy_npc/` 搬來） | 舊站 NPC，在武器室；使用者 2026-12-14 指示不主動攻擊；英雄劍、鐵戰甲留在 `/custom/` |
| 蕭夫人 | `npc/wife_hsiao.c` | 新做，蕭秋山的妻子，住閣樓；盜賊、等級 30、強度 B，不主動攻擊；翠玉髮簪、淡紅女衫，雙手各拿一把蝴蝶短刺 |
| 老廚子 王品 | `npc/wang_pin.c` | 新做，山寨伙房的廚子，強度 B，不主動攻擊；賣紅燒山豬肉（回復氣 20，400 文）、荷葉燜山雞（回復精、氣各 10，350 文）、燒刀子（一壺 1 公升烈酒，300 文），以及饅頭、牛肉包子 |
| 黑風惡煞 季佩、關裴 | `npc/chi_pai.c`、`npc/guan_pai.c` | 季佩守寨門、會關門，戴手指虎；關裴守地下通道 |
| 征西大將軍 神將 | `npc/sen_chun.c` | 收印鑑的謎題 NPC |
| 受傷漢子 | `npc/injured_man.c` | 收武魁龍轉、給鐵鑰匙 |
| 黑風寨土匪、惡賊、悍匪、守衛、黑風護衛 | `npc/bandit*.c`、`npc/hall_guard.c` | 悍匪、守衛、護衛主動攻擊；悍匪在山頂一帶巡邏；山谷中張霸的手下也是黑風寨土匪，張霸動手時一起上 |
| 小夥計 | `npc/waiter.c` | 山腳下，不賣東西 |
| 野獸 | 青竹絲、小黃雀、野兔、老虎、野牛、野馬、野山羊、花鹿、野鴨、土撥鼠、野豬（霧林 ×4）、獼猴（沼澤北邊 ×4） | 只有老虎見人就撲 |

物品：鐵鑰匙、石鑰匙、張霸的人頭，以及王品賣的紅燒山豬肉、荷葉燜山雞、燒刀子在 `npc/obj/`；黃金寶盒、印鑑、石佛在 `obj/`。
虎紋刀、龍紋斬馬刀與舊站 NPC 的其他裝備留在 `/custom/`（自訂裝備庫，圖鑑也用到）。

## 使用者決定（2026-12-12～13）

1. 季佩、關裴、神將的 ID 照舊站拼 `chi pai`、`guan pai`、`sen chun`，姓氏補進 CLAUDE.md 拼音表。
2. 舊文錯字直接改：「除非適為了」→「是」、「是乎」→「似乎」、「使的」→「使得」、「堆在著裡」→「這裡」、「燒的」→「燒得」、「佈置的」→「佈置得」等；鄉間小路的「天氣炎熱」保留不改。
3. 預覽裡虛線的森林格都做成房間（迷宮四周四格、霧林兩格、沼澤北邊、森林西緣），挑兩間各放四隻動物；其他沒走過的出口（香堂、寨內其他方向、樹叢後等）先不開。
4. 紀錄裡路一定要經過、但沒有敘述的三格（偏院、小石屋、地道）由 Claude 新寫。
5. 雜草堆在山腳下這格，`pass 雜草` 進去。
7. 天雷鎚法照做：六招，沒有特殊攻擊、沒有額外加成，升級只增加武學之道。
8. 鳳凰油燈、石佛、東廂房寶劍先只能看。
9. 網頁地圖盡量讓相連的房間落在九宮格內，非不得已不拉遠。
6. 張霸、黑風山土匪、新路線與山谷中照使用者 2026-12-13 的指示。

## 網頁小地圖（2026-12-14 整理）

- 同區相連的房間都落在九宮格內，方向與出口一致，沒有拉長的連線（`tests/test_area_blackwind.py` 會檢查）。
- 往亂石堆的路原本從小徑北邊的森林中往東走，照出口推算會疊在湖畔一帶（和道觀一起看也會疊到三清殿），
  使用者決定改成從沼澤北邊（`swamp_n`）往北三格、再往西北到亂石堆，走在道觀東邊，不疊到任何房間。
- 迷宮東邊、南邊兩格（森林中）移回 maze3 的正東、正南。
- 南邊那格老榕道（banyan1，地圖 15,-20）東西兩側保留空格：east 放蕭秋山與蕭夫人的房間、west 放廚子王品的店（使用者 2026-12-14 改決定，原本預定放黑風道兩側）。
- 山谷中（黑風寨區）刻意放得離寨子很遠，站在山谷中時小地圖不會露出寨子裡的房間。

## 戰場功勳（使用者 2026-12-13～14 給的數值）

被擊殺時給擊殺者戰場功勳（`set("bounty", ([ "military service": N ]))`）：
黑風寨悍匪、黑風寨土匪、黑風寨守衛、王品、蕭秋山 250；蕭夫人 50；季佩、關裴、李洪雲 400；閻狂風 500；張霸 1000。
黑風寨惡賊、黑風護衛不在表上，不給。（2026-12-17 起改由土匪檔 `/feature/npc/outlaw.c` 依等級計算，不再逐隻設定，見 `docs/BANDIT_MERIT.md`。）
