# mods-menu

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · **繁體中文**

Mods 頁面，從 `exit-game` 繪製在「離開遊戲」上方的「Mods」列開啟。它依照遊戲內建的設定頁面繪製（版面、顏色與控制項是在 1080p 下從該頁面量測的）：左上角是標題，下方是斜向分頁形式的模組，左側以列的形式列出所選模組的設定，右側是所選列的說明，左下角是清單中的位置（「2 / 5」），右下角是按鍵提示。

- 它是覆蓋整個遊戲視窗的一個透明視窗，從不取得焦點（`page.cpp`）。開啟期間，`inputblock::hold` 阻止手把與鍵盤輸入傳給遊戲。開啟它的按鍵在放開之前不計。
- 列的類型：標題列開啟一個群組；設定項目可以是滑桿（從 0 到上限，附數字）、開關（文字與膠囊按鈕）、選項（目前項目、「n / 總數」與箭頭）或選項按鈕（帶圓點的圓圈）。停用的列顏色較淡並會略過。長清單會捲動，右側有一條細捲軸。
- 按鍵：上下（十字鍵、搖桿、方向鍵、W 與 S）移動並首尾循環；左右（十字鍵、搖桿、方向鍵、A 與 D）改變數值，按住時連續變化；確認鍵切換開關、跳到選項的下一項或選取選項按鈕；X（或手把西側按鈕）將該列恢復預設；肩鍵或 Q 與 E 切換模組；Esc、Backspace 或返回鍵關閉。滑鼠可以點擊列、滑桿軌道、箭頭、分頁與提示。
- 分頁及其列在 `mods_menu.cpp` 中每個 tick 依各模組自身的狀態產生，所以在任何地方修改的數值都會立即顯示。Vice Patch 的分頁有螢幕濾鏡（`features/filters`），每項是從 0（關閉）到 10（遊戲原樣）的滑桿，下方是「更新」標題與一個開關「啟動時檢查更新」。它對應 `hexabyss-update.ini` 的 `[Vice Patch]` 區段中與濾鏡並列的 `updates=`（1 開，0 關），在遊戲啟動時讀取，所以變更從下次啟動起生效。該檔案用註解說明每項設定（`src/settings_layout.cpp`），在此修改的數值會保留其說明。
- 文字來自 `strings.cpp`，與離開列一樣使用遊戲語言。譯文出自本專案。

試用控制項：在 mods 資料夾中放一個名為 `vicepatch-preview.on` 的空檔案並重新啟動遊戲。第二個分頁「Preview」會顯示所有類型的列，它們有自己的狀態且不會儲存。

以後：其他模組也可以列出自己的分頁。目前只有 Vice Patch 有。
