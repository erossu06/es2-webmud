# 土匪檔：軍人殺死土匪得戰場功勳

使用者指示，2026-12-17（討論串「討論軍人打死土匪給戰勳」，選「土匪檔，全部用公式」）。

## 規則

- 土匪、山賊、盜賊這類匪徒 NPC 一律繼承土匪檔 `/feature/npc/bandit.c`（F_BANDIT）。
- 殺死土匪的玩家得到戰場功勳 = **土匪等級 × 倍數**。
  倍數與官兵檔給盜賊黑道聲望的公式相同：25 級以下 ×1，26～30 ×2，之後每 5 級加 1，61～65 ×9，66 級以上 ×10。
- 只有軍人拿得到戰場功勳（`feature/char/score.c` 的系統規則），土匪檔不另外判斷職業。
- 原本逐隻手動設定的 `set("bounty", ([ "military service": N ]))` 全部拿掉，一律用公式。
- 青邪宮的王機、百里七寒、褰邵衣、陳韋、秦朝天、徐小惡不是土匪，維持原本的手動數值。

## 寫法

土匪檔不管反應（切磋、被殺時說什麼），所以放在 F_FIGHTER 或舊站 legacy_npc 後面一起繼承：

```c
inherit F_FIGHTER;
inherit F_BANDIT;                   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳
```

舊站 NPC（`inherit "/custom/legacy_npc/legacy_npc";`，沒有 include `<npc.h>`）寫路徑 `inherit "/feature/npc/bandit.c";`。

土匪檔**預設主動攻擊**（`attitude "aggressive"`，見 `docs/AGGRESSIVE_NPC.md`）。不主動攻擊的土匪在自己的 `create()` 裡
`set("attitude", "peaceful");`：關裴、蕭秋山、蕭夫人、王品、野羊山探子（野羊山、李家村兩隻）、大統領、賊帥
（使用者指示，2026-12-17）。李家村入侵者（`raider.c`）由突襲事件自己找人動手，也設 peaceful。
喬陰的市井無賴（`/d/qiaoyin/npc/vagabond`）、雪亭鎮的黑衣老人（`/d/snow/npc/oldman`）也繼承土匪檔、不主動攻擊，反應照舊用 F_ROGUE（使用者指示，2026-12-17）。

戰場功勳由 `adm/daemons/chard.c` 在人物被殺時呼叫土匪的 `killed_by()` 發放（PR 635 加的掛鉤）。
原本叫 `/feature/npc/bandit.c` 的舊反應模組（市井無賴、黑衣老人在用）已改名 `/feature/npc/rogue.c`（F_ROGUE）。

李家村突襲的山賊由共用檔 `/d/lee/npc/raider.c` 繼承土匪檔，七種山賊與頭領都跟著生效。

## 各土匪的戰場功勳

| 名字 | 檔案 | 等級 | 原本 | 現在 |
|---|---|---|---|---|
| 黑風寨土匪 | `/d/blackwind/npc/bandit` | 15 | 250 | 15 |
| 黑風寨守衛 | `/d/blackwind/npc/bandit_guard` | 30 | 250 | 60 |
| 黑風寨悍匪 | `/d/blackwind/npc/bandit_rough` | 25 | 250 | 25 |
| 黑風寨惡賊 | `/d/blackwind/npc/bandit_thief` | 20 | 無 | 20 |
| 黑風護衛 | `/d/blackwind/npc/hall_guard` | 35 | 無 | 105 |
| 張霸 | `/d/blackwind/npc/chang_ba` | 67 | 1000 | 670 |
| 季佩 | `/d/blackwind/npc/chi_pai` | 35 | 400 | 105 |
| 關裴 | `/d/blackwind/npc/guan_pai` | 35 | 400 | 105 |
| 蕭秋山 | `/d/blackwind/npc/hsiao_chu_san` | 30 | 250 | 60 |
| 李洪雲 | `/d/blackwind/npc/lee_hon_yun` | 30 | 400 | 60 |
| 王品 | `/d/blackwind/npc/wang_pin` | 30 | 250 | 60 |
| 蕭夫人 | `/d/blackwind/npc/wife_hsiao` | 30 | 50 | 60 |
| 閻狂風 | `/d/blackwind/npc/yen_kuang_phon` | 60 | 500 | 480 |
| 野羊山探子 | `/d/goat/npc/scout` | 30 | 無 | 60 |
| 野羊山毛賊 | `/d/goat/npc/bandit_thug` | 40 | 無 | 160 |
| 野羊山山賊 | `/d/goat/npc/fierce_bandit` | 40 | 無 | 160 |
| 野羊山捍匪 | `/d/goat/npc/rough_bandit` | 50 | 無 | 300 |
| 野羊山探子 | `/d/lee/npc/bandit_scout` | 15 | 無 | 15 |
| 土匪 | `/d/oldpine/npc/bandit` | 10 | 15 | 10 |
| 土匪嘍囉 | `/d/oldpine/npc/bandit_minion` | 5 | 5 | 5 |
| 徐彪 | `/d/oldpine/npc/xue_biao` | 20 | 110 | 20 |
| 盜賊 | `/d/swaylan/forest/npc/bandit` | 10 | 45 | 10 |
| 大統領 | `/d/swaylan/forest/npc/bandit_captain` | 40 | 750 | 160 |
| 大頭目 | `/d/swaylan/forest/npc/bandit_chief` | 20 | 150 | 20 |
| 賊帥 | `/d/swaylan/forest/npc/bandit_general` | 50 | 1000 | 300 |
| 小頭目 | `/d/swaylan/forest/npc/bandit_leader` | 15 | 100 | 15 |
| 野羊山毛賊 | `/d/lee/npc/bandit_thug` | 40 | 50 | 160 |
| 野羊山山賊 | `/d/lee/npc/fierce_bandit` | 40 | 80 | 160 |
| 野羊山捍匪 | `/d/lee/npc/rough_bandit` | 50 | 100 | 300 |
| 歐陽建 | `/d/lee/npc/ou_yang_chien` | 70 | 800 | 700 |
| 公孫歸 | `/d/lee/npc/gong_sun_gui` | 70 | 600 | 700 |
| 司馬強 | `/d/lee/npc/si_ma_chiang` | 70 | 500 | 700 |
| 西門智 | `/d/lee/npc/hsi_men_chih` | 70 | 1000 | 700 |

主動攻擊另見 `docs/AGGRESSIVE_NPC.md`（統一改用 `set("attitude", "aggressive")`）。
