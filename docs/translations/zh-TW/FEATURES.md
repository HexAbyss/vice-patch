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
| [震動](#震動) | 手把對你在 Vice Patch 畫面上的操作作出回饋 |

模組讀取遊戲設定的語言，因此「離開遊戲」列及其離開畫面會使用該語言。如果讀不到這項設定，則依暫停選單中的文字判斷語言。

## 離開遊戲

暫停選單沒有離開遊戲的方法。此功能在清單末端、Mods 之後加入一列。

- 從 Mods 向下或從地圖向上移動即可選取，可用十字鍵、搖桿或方向鍵。點擊也可以。
- 遊戲自身的反白會離開原本的列，因此只有一列看起來被選取。
- 確認後會開啟遊戲自帶的全螢幕提示，包含「儲存並離開」、「取消」和「不儲存離開」。最後一項需要長按，輕按不會有任何反應。「取消」返回暫停選單，離開時會像關閉按鈕一樣關閉遊戲視窗。
- 「儲存並離開」只有在磁碟上核實了新存檔後才關閉遊戲；如果找不到存檔資料夾，則在遊戲完成儲存後關閉。如果無法確認儲存，遊戲保持開啟，畫面會提供重試、取消或不儲存離開。
- 當無法使用遊戲的畫面時，Vice Patch 會改為繪製自己的「是/否」提問。它的按鍵提示依你最後使用的裝置顯示 Xbox 字母、PlayStation 圖形或鍵盤按鍵，顯示期間遊戲收不到輸入。

詳情：[src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.zh-TW.md)。

## 略過開場

遊戲開場是一個深色畫面並等待按鍵。修補程式從遊戲記憶體得知該開場正在顯示，並替你按下按鈕，優先使用手把，備用為按鍵：Shift，在搭配 TrueKeys 的原生啟動器上則是 Enter。略過後，遊戲顯示你所用裝置（PlayStation 或 Xbox 手把）的按鍵提示。

詳情：[src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.zh-TW.md)。

## 手把指標

用手把遊玩時滑鼠指標仍停留在畫面上。手把第一次輸入時它會隱藏，鍵盤或滑鼠第一次輸入時重新出現。在標題畫面上無論使用哪種裝置它都保持隱藏。

詳情：[src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.zh-TW.md)。

## Mods 頁面

暫停選單末端，「Mods」列位於「離開遊戲」上方。確認（或點擊）會開啟遊戲內建的設定畫面，裡面只有一個分頁 Vice Patch：螢幕濾鏡，下方是「啟動時檢查更新」（更新）。

- 這個畫面由遊戲像其他設定一樣繪製與操作，包括所選列的說明和按鍵提示。文字使用遊戲語言。
- 遊戲的恢復預設按鍵恢復所選列，全部恢復按鍵恢復所有列：濾鏡為 10（遊戲原樣），更新檢查開啟。遊戲本身的設定不受影響。
- 選擇會立即儲存到 `hexabyss-update.ini`，如果你喜歡手動編輯，檔案中每項都有註解說明。
- 當無法使用遊戲畫面時（例如遊戲更新之後），Vice Patch 會以同樣的風格繪製自己的頁面，設定相同。在該頁面上，肩鍵或 Q 與 E 切換模組，X 鍵或按鈕將該列恢復預設，返回鍵關閉頁面。

詳情：[src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.zh-TW.md)。

## 螢幕濾鏡

遊戲在畫面邊緣與頂端加了暗角，在畫面上加了暖色調的黃綠色，部分效果中還有底片顆粒、鏡頭色散與畸變，以及炎熱地面上的熱浪。每項在 Mods 頁面的 Vice Patch 分頁中都有一個滑桿：0 表示移除，10 保持遊戲原樣（預設）。選擇會被記住。

詳情：[src/features/filters/README.md](../../../src/features/filters/docs/README.zh-TW.md)。

## 震動

使用手把遊玩時，Vice Patch 自帶的畫面會用馬達的短促震動作出回饋。

- Mods 頁面（由模組自行繪製時）：開啟時、每次在列之間移動、每次改變數值以及返回時震動一次。L1（LB）在手把左側感受到，R1（RB）在右側。
- 離開遊戲：離開畫面開啟時和每次選擇時震動，無法確認儲存時再震動一次。
- 更新頁面：出現時震動兩下，每次選擇震動一下，結束時再震動一次，表示更新是否成功。
- 使用鍵盤和滑鼠時手把不會震動，也沒有關閉震動的設定。
- 適用於 Xbox 手把、DualSense、DualSense Edge 和 DualShock 4，支援 USB 或藍牙連接。目前只在透過 USB 連接的 DualSense 上試過。

詳情：[DEVELOPING.md](DEVELOPING.md)。
