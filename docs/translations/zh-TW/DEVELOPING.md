# 開發

[English](../../DEVELOPING.md) · [Português (Brasil)](../pt-BR/DEVELOPING.md) · [Português (Portugal)](../pt-PT/DEVELOPING.md) · [Español (España)](../es-ES/DEVELOPING.md) · [Español (México)](../es-MX/DEVELOPING.md) · [Français](../fr-FR/DEVELOPING.md) · [Deutsch](../de-DE/DEVELOPING.md) · [Italiano](../it-IT/DEVELOPING.md) · [Polski](../pl-PL/DEVELOPING.md) · [Русский](../ru-RU/DEVELOPING.md) · [한국어](../ko-KR/DEVELOPING.md) · [简体中文](../zh-CN/DEVELOPING.md) · **繁體中文**

## 配置

```
src
├── main.cpp          DLL 的進入點與迴圈；不知道任何功能
├── features.cpp      功能清單，每行一個
├── features.h
├── shared            多個功能使用的程式碼
│   ├── devices.cpp
│   ├── diagnostic.cpp
│   ├── extenderrows.cpp
│   ├── feature.h
│   ├── game.cpp
│   ├── gamelang.cpp
│   ├── gamestart.cpp
│   ├── hook.cpp
│   ├── inifile.cpp
│   ├── input.cpp
│   ├── inputblock.cpp
│   ├── lastinput.cpp
│   ├── layered.h
│   ├── log.cpp
│   ├── pad.cpp
│   ├── palms.cpp
│   ├── palms_data.cpp
│   ├── pausehook.cpp
│   ├── pausemenu.cpp
│   ├── question.cpp
│   ├── settings.cpp
│   ├── texthook.cpp
│   ├── ui.cpp
│   ├── window.cpp
│   └── update        更新器：檢查、下載、取代檔案（不含繪製）
└── features          每項修正一個資料夾，各有自己的 README.md
    ├── exit-game
    ├── filters
    ├── mods-menu
    ├── pad-cursor
    ├── skip-start
    └── update
tests                 由 test.bat 執行的檢查
scripts               sign-update.ps1，用於簽署發行版本
```

`main.cpp` 啟動一個執行緒，對每個功能呼叫一次 `init`，再以迴圈呼叫其 `tick`。一個 `Feature` 由名稱、`init`、`tick` 組成，並可選擇帶 `start`、`busy` 與 `first` 旗標（見 `src/shared/feature.h`）。遊戲啟動分為兩個階段：標記為 `first` 的功能在遊戲啟動後開始（`gamestart.cpp`），其餘功能要等它們都不再 `busy` 時才開始。目前第一階段是更新器與 pad cursor（指標在更新頁面上必須保持隱藏）。遊戲一啟動就會找到它的輸入並對遊戲隱藏，讓第一階段的頁面能阻止遊戲對輸入做出反應。

要加入一項修正，請建立 `src/features/<name>/`，撰寫一個 `Feature` 並加入 `src/features.cpp`。`build.bat` 個別編譯每個資料夾，因此不同功能之間的檔名可以重複。「每個資料夾獨立」的唯一例外是 `src/shared/update/`，`build.bat` 在單獨一行列出它。

## 共用程式碼

| 檔案 | 提供的內容 |
|---|---|
| `game.cpp` | 從記憶體讀取的遊戲狀態 |
| `window.cpp` | 尋找遊戲視窗以及判斷它是否在最前方 |
| `devices.cpp` | 最近一次真實輸入的裝置，由模組自行判斷：鍵盤與滑鼠透過低階掛鉤，手把透過 XInput 與 Windows.Gaming.Input（依廠商區分 PlayStation 與 Xbox） |
| `input.cpp` | 供按鍵提示與指標使用的最後輸入裝置（鍵盤滑鼠或手把，以及哪種手把），來自 `devices.cpp` |
| `pad.cpp` | 來自 SDL3 與 XInput 的手把按鈕，用於我們自己畫面回應的按鍵 |
| `inputblock.cpp` | 在每條路徑上對遊戲隱藏輸入（啟動器的表、SDL、XInput、鍵盤訊息與輪詢），並向遊戲讀取的內容加入手把按鈕 |
| `pausehook.cpp` | 在遊戲建立暫停清單時加入列，將它們與其他模組的列區分開，並察覺在其上的確認（方法見 [PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)） |
| `extenderrows.cpp` | 當載入了自帶暫停列的指令碼擴充器時，向它要求兩個暫停列 |
| `texthook.cpp` | 遊戲標籤使用的自訂文字 |
| `pausemenu.cpp` | 哪一列暫停項目被選取，以及（備用方式中）用遊戲自身的程式碼把某列畫成未選取 |
| `gamelang.cpp` | 遊戲中設定的語言，從暫停選單文字讀取 |
| `lastinput.cpp` | 表示最後使用哪類裝置的位元組：只寫入，讓遊戲的按鍵提示跟隨 `devices.cpp` 找到的裝置 |
| `gamestart.cpp` | 遊戲何時已啟動（從遊戲記憶體讀到開場的 HUD 元件顯示），由此開始啟動階段，以及開場是否正在顯示 |
| `settings.cpp` | 玩家的選擇，保存在 mods 資料夾的 `hexabyss-update.ini` 中：語言、星號提議以及各模組的數值 |
| `inifile.cpp` | 編排該檔案的一個區段，每組設定上方有標題與說明，每個值後面有解釋，便於手動編輯（值改變時 `setValue` 保留解釋）；`src/settings_layout.cpp` 列出 Vice Patch 區段的分組（在此保存新設定的功能需加入自己的分組），`main.cpp` 在啟動時執行一次 |
| `ui.cpp` | 遊戲的標題字型、底列的提示以及回應它們的按鍵與按鈕 |
| `question.cpp` | 遊戲風格的提問面板及其答案，由離開遊戲與更新器使用 |
| `layered.h` | 在遊戲的 1080p 版面上放置透明視窗並在其中繪製 |
| `palms.cpp`, `palms_data.cpp` | 全螢幕頁面的棕櫚樹剪影，來自兩個遮罩 |
| `update/` | 尋找較新的發行版本、驗證與取代檔案，以及同一處理程序中的模組如何共用檢查（見 [UPDATING.md](UPDATING.md)） |
| `hook.cpp`, `log.cpp` | 掛鉤（包括多個模組同時安裝時掛到其他模組已掛鉤的函式上）與記錄檔 |

## 建置與試用

`build.bat` 產生 `build\dist\VicePatch.dll`。關閉遊戲，將 DLL 複製到它的 `mods` 資料夾，啟動遊戲。記錄檔是 DLL 旁的 `VicePatch.log`，上一次執行的記錄檔是 `VicePatch.previous.log`。

`test.bat` 建置並執行檢查，這些檢查不需要遊戲。

## 容易踩到的坑

- `windows.h` 定義了 `near` 與 `small`；不要用它們當名稱。
- 定義 `NOMINMAX`，並在 GDI+ 中使用 `std::min` 與 `std::max`。
- `__try` 只能用於沒有需要展開的 C++ 物件的小函式。
- 遊戲的記憶體配置來自某一個版本。如果找不到某個表，功能會記入記錄檔且不做任何事。
- 其他模組會掛鉤相同的函式，而且常在同一瞬間。請使用 `hook::installOrChain`，它讀取一次開頭位元組且僅在未變化時寫入，不要依賴掛鉤的執行順序。
- 加到暫停清單的列靠標籤尋找，絕不靠在清單中的位置：其他模組也會在前後加入列。
