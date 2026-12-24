# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · **繁體中文**

遊戲開場是一個深色畫面，底部有兩個按鍵提示（帳號選擇與「Player」），在玩家按下按鈕前什麼都不做。此功能替玩家按下按鈕。

它屬於啟動流程的第二階段，所以要等更新頁面消失後才開始（見 update 功能）。它透過 `shared/gamestart.cpp` 得知開場畫面正在顯示，更新功能也使用它：遊戲有一個 HUD 元件，從第一個畫面一直顯示到按下按鈕為止，修補程式從遊戲記憶體讀取它是否顯示（不從螢幕讀取任何內容，所以與顯示器、顯示卡和顏色無關）。只要它還在顯示，就每半秒按一次按鈕，直到元件消失（最多 120 次）。遊戲在開場的最初幾秒（約七秒）忽略按鈕，所以前幾次按下沒有效果，之後的某一次會通過畫面。手把優先：它的 A 鍵會加到遊戲從手把讀取的內容中（`inputblock::press`）。沒有手把時，用 `SendInput` 傳送 Shift；有手把時只使用手把的 A，讓遊戲以手把模式啟動。畫面顯示期間無論使用哪種輸入，滑鼠指標都保持隱藏。遊戲視窗不在最前方或暫停選單開啟時，什麼都不會發生。

遊戲自身的按鍵提示跟隨 `shared/devices.cpp` 辨識出的裝置：`shared/input.cpp` 將其按鍵盤、Xbox 或 PlayStation 寫入啟動器保存最後輸入類型的那個位元組（`shared/lastinput.cpp`，執行時依程式碼特徵尋找）。如果找不到該位元組，記錄檔會說明。
