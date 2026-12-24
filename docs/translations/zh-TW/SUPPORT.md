# 支援

[English](../../../SUPPORT.md) · [Português (Brasil)](../pt-BR/SUPPORT.md) · [Português (Portugal)](../pt-PT/SUPPORT.md) · [Español (España)](../es-ES/SUPPORT.md) · [Español (México)](../es-MX/SUPPORT.md) · [Français](../fr-FR/SUPPORT.md) · [Deutsch](../de-DE/SUPPORT.md) · [Italiano](../it-IT/SUPPORT.md) · [Polski](../pl-PL/SUPPORT.md) · [Русский](../ru-RU/SUPPORT.md) · [한국어](../ko-KR/SUPPORT.md) · [简体中文](../zh-CN/SUPPORT.md) · **繁體中文**

## 出現問題時

1. 確認 `VicePatch.dll` 在 `mods` 資料夾中（在啟動器中：**Mods > Open folder**），而且你是在複製之後啟動遊戲。
2. 在啟動器中查看 **Mods** 與 **Console**。模組應顯示為已載入。
3. 開啟 DLL 旁的 `VicePatch.log`。它會說明找到的遊戲版本以及暫停選單的狀態。如果版本無法辨識，DLL 會刻意什麼都不做。
4. 取代 DLL 前請關閉遊戲。遊戲執行時 Windows 會鎖定該檔案。
5. 如果遊戲當機、無法啟動或看起來不對，請只用 Vice Patch 試一次：把其他模組全部移出 `mods` 資料夾（放到別處），保留 `VicePatch.dll` 並啟動遊戲。如果正常，就把其他模組一個一個放回去，每次都啟動遊戲，直到問題再次出現。最後放回的那個就是與 Vice Patch 不相容的模組。

## 仍未解決

建立[錯誤回報](https://github.com/HexAbyss/vice-patch/issues/new/choose)，並附上 `VicePatch.log`、啟動器版本與 Vice Patch 版本。說明還使用了哪些模組，以及 `mods` 資料夾中只有 Vice Patch 時問題是否仍然出現（上面的第 5 步）。如果找到了不相容的模組，請說出名稱：這樣才能為所有人修正。

## 其他問題

關於本修補程式修正了什麼或如何建置的問題，請發到 [issues](https://github.com/HexAbyss/vice-patch/issues)。
