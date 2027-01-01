# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · **繁體中文**

遊戲開場是一個深色畫面，底部有兩個按鍵提示（帳號選擇與「Player」），在玩家按下按鈕前什麼都不做。此功能替玩家按下按鈕。

此功能在更新頁面關閉後開始。它使用 `shared/gamestart.cpp` 檢查標題畫面的 HUD、視窗焦點和暫停狀態。遊戲在最初幾秒忽略輸入，因此只要標題畫面還在，就每半秒重試一次，最多 120 次。該畫面上指標保持隱藏。

當啟動器的輸入表可用且接上手把時，`inputblock::press` 會把 A 加到手把讀數中，讓遊戲以手把模式啟動。否則，此功能用 `SendInput` 按下 Shift。在載入了 TrueKeys 的原生啟動器上，則改為按 Enter。TrueKeys 的標準選單按鍵把 Enter 和滑鼠左鍵對應到空白鍵，用於接受設定檔。自訂的 Enter 綁定可能改變這項行為。

鍵盤方式在送出按鍵前會確認遊戲視窗仍在最前方。按 Enter 前會等使用者放開 Enter、Alt、Ctrl、Shift 和 Windows 鍵，以免觸發快捷鍵。

用遊戲產生自己的 Windows 程式的啟動器，可能在任何玩家拿到手把之前就自行略過該畫面，遊戲隨後可能顯示控制器已中斷連線。DLL 在載入時關閉此行為（`src/main.cpp`），因此只有本功能略過該畫面。該啟動器較快的首次載入也會一併關閉。

遊戲自身的按鍵提示跟隨 `shared/devices.cpp` 辨識出的裝置：`shared/input.cpp` 將其按鍵盤、Xbox 或 PlayStation 寫入啟動器保存最後輸入類型的那個位元組（`shared/lastinput.cpp`，執行時依程式碼特徵尋找）。如果找不到該位元組，記錄檔會說明。
