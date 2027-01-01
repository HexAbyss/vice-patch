# Vice Patch

一個 DLL 裡的修正與小功能。可以把它看作非官方修補程式：每項修正都有自己的資料夾，可以單獨閱讀。

![Vice Patch](../../../art/vice-patch-banner.png)

[English](../../../README.md) · [Português (Brasil)](../pt-BR/README.md) · [Português (Portugal)](../pt-PT/README.md) · [Español (España)](../es-ES/README.md) · [Español (México)](../es-MX/README.md) · [Français](../fr-FR/README.md) · [Deutsch](../de-DE/README.md) · [Italiano](../it-IT/README.md) · [Polski](../pl-PL/README.md) · [Русский](../ru-RU/README.md) · [한국어](../ko-KR/README.md) · [简体中文](../zh-CN/README.md) · **繁體中文**

## 安裝

1. 下載 [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip)。
2. 解壓縮到 `mods` 資料夾（在啟動器中：**Mods > Open folder**）。壓縮檔最上層就是 `VicePatch.dll` 與授權條款，直接解壓縮到 `mods` 即可。
3. 啟動遊戲。

不需要安裝程式，不需要命令列，也不需要額外的資料夾。要移除，刪除 `VicePatch.dll` 即可。

之後的版本可以自行更新：DLL 會在遊戲啟動時檢查新版本，遊戲載入完成後顯示全螢幕頁面，安裝任何內容前都會先詢問。要關閉此功能，請在暫停選單的 Mods 頁面中，關閉「更新」下的「啟動時檢查更新」；之後不會送出任何要求。詳情見 [docs/UPDATING.md](UPDATING.md)。

## 功能

- **離開遊戲：** 在暫停選單末端加入「離開遊戲」一列，使用遊戲語言，點選後開啟遊戲內建的畫面，可選擇儲存並離開、取消或長按不儲存離開。當啟動器提供其資料資料夾時，「儲存並離開」會先確認其中出現了新的自動存檔，然後再關閉。
- **Mods 頁面：** 「離開遊戲」上方的「Mods」列會開啟遊戲內建的設定畫面，其中有 Vice Patch 分頁，可以移除遊戲的螢幕濾鏡，並附有更新檢查開關。
- **螢幕濾鏡：** 暗角、黃綠色調、底片顆粒、鏡頭效果與熱浪，都可以在 Mods 頁面中減弱或關閉。
- **略過開場：** 自動通過黑暗的標題畫面。在載入了 TrueKeys 的原生啟動器上，鍵盤備用方式會按 Enter 接受設定檔。可用的手把仍然優先。
- **手把游標：** 使用手把遊玩時，滑鼠指標不再出現在遊戲中。一旦使用鍵盤或滑鼠，它會重新出現。
- **震動：** 使用手把時，模組自帶的畫面會對每次移動和選擇給出一次短促的震動。
- **更新：** 有新版本時，遊戲內的全螢幕頁面會通知你，經你同意後安裝。該頁面有自己的語言切換。

[docs/FEATURES.md](FEATURES.md) 說明每一項功能。

Vice Patch 在加入 Mods 和離開遊戲之前，會先確認暫停選單裡有設定這一列。這樣，當由 Vice Patch 自己加入這些列時，商店裡的說明和物品計數器不會重複出現。

Vice Patch 支援 Xbox 與 PlayStation（DualSense）手把，也支援鍵盤與滑鼠。PlayStation 手把不需要 Steam 就能在 Mods 與離開遊戲兩列之間移動：Vice Patch 直接從遊戲讀取的輸入中取得。對於用遊戲產生自己的 Windows 程式的啟動器，也是如此。這類啟動器也可能自行略過標題畫面，或加入自己的離開項目。Vice Patch 在載入時關閉這兩者，使它們各只發生一次。關閉前者時，啟動器較快的首次載入也一併關閉。

## 記錄檔

DLL 會在自身旁邊寫入 `VicePatch.log`，並將上一次執行的記錄保留為 `VicePatch.previous.log`。記錄檔包含偵測到的版本與語言、暫停選單的狀態，以及以 `diagnostic:` 開頭的行中的 Windows 版本、mods 資料夾中的檔案（名稱與大小）、遊戲處理程序中載入的其他模組數量，其中有多少屬於已知會掛鉤遊戲的類型。記錄檔不會寫入資料夾名稱、程式名稱或其他個人資料，任何內容都不會離開你的電腦。回報問題時請附上記錄檔，並說明你還在使用哪些模組。如果遊戲當掉或出現異常，請嘗試在 `mods` 資料夾中只保留 `VicePatch.dll` 執行一次。如果正常，請把其他模組逐一放回，找出與它不相容的那個並告訴我們。步驟見 [SUPPORT.md](SUPPORT.md)。

## 建置

安裝含有「Desktop development with C++」的 Visual Studio 或 Build Tools，然後執行 `build.bat`。DLL 位於 `build\dist\VicePatch.dll`。程式碼說明見 [docs/DEVELOPING.md](DEVELOPING.md)。

想在暫停選單中加入列的模組作者，可以參照 [docs/PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)，讓不同模組的列一起運作。

## 參與貢獻

在遊戲裡發現問題？請開 issue。知道怎麼修正？請送出 pull request。兩者都歡迎，做法見 [CONTRIBUTING.md](CONTRIBUTING.md)。另請參閱 [SUPPORT.md](SUPPORT.md) 與 [SECURITY.md](SECURITY.md)。所有參與者都遵守[行為準則](CODE_OF_CONDUCT.md)。

## 授權

MIT，見 [LICENSE](../../../LICENSE)。
