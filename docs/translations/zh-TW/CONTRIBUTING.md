# 參與貢獻

[English](../../../CONTRIBUTING.md) · [Português (Brasil)](../pt-BR/CONTRIBUTING.md) · [Português (Portugal)](../pt-PT/CONTRIBUTING.md) · [Español (España)](../es-ES/CONTRIBUTING.md) · [Español (México)](../es-MX/CONTRIBUTING.md) · [Français](../fr-FR/CONTRIBUTING.md) · [Deutsch](../de-DE/CONTRIBUTING.md) · [Italiano](../it-IT/CONTRIBUTING.md) · [Polski](../pl-PL/CONTRIBUTING.md) · [Русский](../ru-RU/CONTRIBUTING.md) · [한국어](../ko-KR/CONTRIBUTING.md) · [简体中文](../zh-CN/CONTRIBUTING.md) · **繁體中文**

感謝你的協助。Vice Patch 是一個 DLL，包含對遊戲的修正與小型補充。每項修正都在自己的資料夾中，因此一次貢獻通常就是一個資料夾加清單中的一行。

## 在遊戲中發現問題？

你不需要寫程式。如果遊戲表現異常而修補程式可能修正它，請用「Fix or feature suggestion」表單[建立 issue](https://github.com/HexAbyss/vice-patch/issues/new/choose)。說明問題發生在遊戲的什麼地方、你看到什麼、原本期望什麼。影片或螢幕截圖很有幫助，如果與修補程式有關，`VicePatch.log` 也很有用。

## 有修正方法？

請送出拉取請求。一項新修正就是 `src/features/<name>/` 下一個帶 `README.md` 的資料夾，加上 `src/features.cpp` 中的一行。[docs/DEVELOPING.md](DEVELOPING.md) 說明程式碼的配置，下面的步驟涵蓋其餘部分。如果不確定想法是否合適，請先建立 issue 詢問。

## 變更應放在哪裡

- **對遊戲的修正或小型補充：** 放在這裡，作為 `src/features/` 下的功能資料夾。
- **離開列的翻譯：** 放在這裡的 `src/features/exit-game/strings.cpp`。只有葡萄牙語（巴西）與英語與遊戲自身文字核對過，因此歡迎以該語言遊玩的母語使用者提出修正。

## 開始之前

1. 查看[未關閉的 issue](https://github.com/HexAbyss/vice-patch/issues)。如果沒有你的想法，請新建一個並說明你打算做什麼。
2. 在名為 `feat/...` 或 `fix/...` 的分支上工作。不要向 `main` 提交。
3. 讓拉取請求保持小而單一。

## 每項變更都應遵守

- 僅限離線。這裡的任何內容都不得涉及線上遊戲。
- 一個 DLL，沒有安裝程式，使用者不需要額外檔案。安裝方式仍是「把一個檔案複製到 `mods`」。
- 儲存庫中不放遊戲檔案、金鑰或擷取出的素材。修補程式運作時的截圖可以。
- 每個功能有自己帶 `README.md` 的資料夾。第二個功能需要的程式碼移到 `src/shared/`；在那之前留在該功能內。
- 程式碼、文件與提交訊息用英語撰寫。

## 建置

需要 Visual Studio 或帶「Desktop development with C++」的 Build Tools。在儲存庫資料夾中執行：

```
build.bat
```

它會產生 `build\dist\VicePatch.dll`。在遊戲關閉時將其複製到 `mods` 資料夾，然後在遊戲中試用你的變更。[docs/DEVELOPING.md](DEVELOPING.md) 解釋程式碼的配置。

## 建立拉取請求

- 說明改了什麼、為什麼改，以及如何測試。如果沒有在遊戲中執行，請說明。
- 用 `Closes #N` 連結它要關閉的 issue。
- 填寫拉取請求範本。

由維護者審查並合併。請不要合併自己的拉取請求。

## 測試

一份好的測試回報和修補一樣有用。說明使用的遊戲版本與啟動器版本、做了什麼、看到什麼，並附上 `VicePatch.log`（如果相關的是上一次執行，也要附上 `VicePatch.previous.log`）。

參與貢獻即表示你同意依 [MIT 授權](../../../LICENSE)發布你的作品，並遵守[行為準則](CODE_OF_CONDUCT.md)。
