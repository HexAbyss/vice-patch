# 功能

[English](../../FEATURES.md) · [Português (Brasil)](../pt-BR/FEATURES.md) · [Português (Portugal)](../pt-PT/FEATURES.md) · [Español (España)](../es-ES/FEATURES.md) · [Español (México)](../es-MX/FEATURES.md) · [Français](../fr-FR/FEATURES.md) · [Deutsch](../de-DE/FEATURES.md) · [Italiano](../it-IT/FEATURES.md) · [Polski](../pl-PL/FEATURES.md) · [Русский](../ru-RU/FEATURES.md) · [한국어](../ko-KR/FEATURES.md) · [简体中文](../zh-CN/FEATURES.md) · **繁體中文**

Vice Patch 的全部功能，每項一節。每個功能在 `src/features/` 下的資料夾中還有一份 README，說明其運作細節。

| 功能 | 作用 |
|---|---|
| [離開遊戲](#離開遊戲) | 暫停選單末端的「離開遊戲」列 |
| [Mods 頁面](#mods-頁面) | 離開列上方的「Mods」列，以及包含各模組設定的頁面 |
| [螢幕濾鏡](#螢幕濾鏡) | 移除遊戲的暗角、色調、顆粒、鏡頭效果與熱浪 |
| [略過開場](#略過開場) | 自動通過深色標題畫面 |
| [手把指標](#手把指標) | 使用手把時隱藏滑鼠指標 |

遊戲語言從遊戲自身暫停選單的文字中讀取，因此「離開遊戲」列及其確認問題跟隨遊戲中設定的語言。

## 離開遊戲

暫停選單沒有離開遊戲的方法。此功能在清單末端、Mods 之後加入一列。

- 從 Mods 向下或從地圖向上移動即可選取，可用十字鍵、搖桿或方向鍵。點擊也可以。
- 遊戲自身的反白會離開原本的列，因此只有一列看起來被選取。
- 確認後會顯示與遊戲存檔和讀檔提示風格一致的問題。「是」像關閉按鈕一樣關閉遊戲視窗；「否」返回選單。
- 按鍵提示依你最後使用的裝置顯示 Xbox 字母、PlayStation 圖形或鍵盤按鍵。
- 問題顯示期間遊戲收不到輸入，因此回答時不會同時按到選單中的按鈕。

詳情：[src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.zh-TW.md)。

## 略過開場

遊戲開場是一個深色畫面並等待按鍵。修補程式從遊戲記憶體得知該開場正在顯示，並替你按下按鈕，優先使用手把，備用為 Shift。略過後，遊戲顯示你所用裝置（PlayStation 或 Xbox 手把）的按鍵提示。

詳情：[src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.zh-TW.md)。

## 手把指標

用手把遊玩時滑鼠指標仍停留在畫面上。手把第一次輸入時它會隱藏，鍵盤或滑鼠第一次輸入時重新出現。在標題畫面上無論使用哪種裝置它都保持隱藏。

詳情：[src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.zh-TW.md)。

## Mods 頁面

暫停選單末端，「Mods」列位於「離開遊戲」上方。確認（或點擊）會開啟一個仿照遊戲設定頁面製作的頁面：頂端的分頁是各模組，左側的列是所選模組的設定，右側是所選列的說明。

- 上下在列之間移動，左右改變數值（按住會連續變化），肩鍵或 Q 與 E 切換模組，X 鍵或按鈕將該列恢復預設，返回鍵關閉頁面。
- 所有內容也都可以點擊。頁面有遊戲風格的滑桿、開關、選項與選項按鈕。
- Vice Patch 的分頁有螢幕濾鏡，下方是「啟動時檢查更新」（更新）。選擇保存在 `hexabyss-update.ini` 中，如果你喜歡手動編輯，檔案中每項都有註解說明。
- 頁面使用遊戲語言，開啟時覆蓋暫停選單；在此期間遊戲收不到輸入。

詳情：[src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.zh-TW.md)。

## 螢幕濾鏡

遊戲在畫面邊緣與頂端加了暗角，在畫面上加了暖色調的黃綠色，部分效果中還有底片顆粒、鏡頭色散與畸變，以及炎熱地面上的熱浪。每項在 Mods 頁面的 Vice Patch 分頁中都有一個滑桿：0 表示移除，10 保持遊戲原樣（預設）。選擇會被記住。

詳情：[src/features/filters/README.md](../../../src/features/filters/docs/README.zh-TW.md)。
