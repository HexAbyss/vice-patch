# 更新

[English](../../UPDATING.md) · [Português (Brasil)](../pt-BR/UPDATING.md) · [Português (Portugal)](../pt-PT/UPDATING.md) · [Español (España)](../es-ES/UPDATING.md) · [Español (México)](../es-MX/UPDATING.md) · [Français](../fr-FR/UPDATING.md) · [Deutsch](../de-DE/UPDATING.md) · [Italiano](../it-IT/UPDATING.md) · [Polski](../pl-PL/UPDATING.md) · [Русский](../ru-RU/UPDATING.md) · [한국어](../ko-KR/UPDATING.md) · [简体中文](../zh-CN/UPDATING.md) · **繁體中文**

從 0.1.0-alpha 之後的版本起，DLL 可以在遊戲內自行更新。它會先詢問，而且從不重新啟動遊戲。

## 你看到的內容

遊戲啟動時，DLL 會在模組的其他任何部分執行之前尋找較新的發行版本。資訊清單在遊戲載入期間於背景取得，因此如果有頁面，遊戲開場一顯示它就會出現。如果有更新，標題畫面上會出現全螢幕頁面，左側是有更新的模組，右側是所選模組的詳情與版本說明。Skip-start 與其他修正會等你回答：

- **全部更新**下載新檔案並放到位。安裝時每個模組所在列顯示進度條，之後顯示勾號或驚嘆號，期間你可以在模組之間移動。完成後，**關閉遊戲**會關閉遊戲以便載入新版本，**繼續遊戲**則返回已經載入好的遊戲。
- **稍後**關閉頁面，一天內不再詢問。

頁面可以用鍵盤、手把或滑鼠操作，開啟期間遊戲看不到任何輸入。左下角的語言分頁條（左右方向鍵、手把的 LB 與 RB，或點擊）可切換頁面語言。它以遊戲語言開始，選擇會被記住。

更新成功後，頁面會提議一次在瀏覽器中開啟儲存庫，方便你加星號。不會替你加任何東西：只開啟頁面。

在取代任何內容之前會檢查檔案，如果有任何失敗，舊檔案保持原樣。

要關閉這一切，請從暫停選單開啟 Mods 頁面，關閉「更新」下的「啟動時檢查更新」。下次啟動遊戲時生效，之後完全不送出任何要求：在建立任何連線之前就略過檢查。該開關是 `hexabyss-update.ini` 的 `[Vice Patch]` 區段中的 `updates=0`，與模組的其他選擇放在一起。你的選擇（語言、每個模組的「稍後」、是否提議過星號）保存在同一資料夾的 `hexabyss-update.ini` 中。

唯一的要求送往 GitHub，因此 GitHub 能看到你的 IP 位址與一個通用用戶端名稱。不傳送其他任何內容。

## 運作方式

1. 模組儲存庫的最新發行版本包含 `update.json`（資訊清單）與 `update.json.sig`。資訊清單記錄模組名稱、版本、發行標籤、可選的版本說明，以及每個檔案的名稱、來源的發行附件、SHA-256 與大小。版本說明是一段文字或每種語言一段（最多 16 種語言，長度以資訊清單的 128 KiB 為限）；頁面顯示玩家語言的說明，否則顯示同一語言的其他地區版本，再否則顯示英語。每行可以用標記開頭歸入某個分組：`[new]`（新功能）、`[better]`（改進）、`[fix]`（修正）或 `[thanks]`（致謝）。頁面自己用玩家語言寫分組標題，只顯示有內容的分組，說明過長時可捲動（方向鍵、十字鍵或搖桿，或滑鼠滾輪）。沒有標記的行作為一般文字顯示在各分組上方。
2. DLL 下載這兩個檔案，用內建的公開金鑰檢查簽章，如果未簽署、不屬於本模組或不比已安裝版本新，就忽略該發行版本。
3. 同意後下載每個檔案，並將其大小與 SHA-256 和資訊清單比較。
4. 在 Windows 上，已載入的 DLL 不能被覆寫或刪除，但可以改名。因此 `VicePatch.dll` 變為 `VicePatch.dll.old`，新檔案使用原名稱，`.old` 在下次啟動遊戲時刪除。如果任何步驟失敗，已完成的步驟會復原。

### 安全性

- 簽章是對資訊清單 SHA-256 的 ECDSA P-256 簽章，使用 Windows 內建的加密功能驗證。僅接管 GitHub 帳戶不足以發送更新：私密金鑰保存在維護者的電腦上，而不是 GitHub 上。
- 僅限 HTTPS，僅限 `github.com/<the mod's repository>/releases/`，檔名僅由字母、數字與 `. _ -` 組成且不含資料夾。
- 不高於已安裝版本的版本會被忽略，因此舊的已簽署資訊清單無法讓任何人倒退。
- 如果 DLL 被改名，更新保持關閉，因為更新會在改名的檔案旁留下第二份複本。

### 多個模組

帶有此模組功能的模組在遊戲內透過一個具名記憶體區塊（以處理程序命名）互相發現。最先啟動的是領頭模組：它檢查所有已註冊的模組，並顯示一個列出全部更新的頁面。其他模組只做註冊。每個更新都用其所屬模組的金鑰驗證。模組自己的開關（`hexabyss-update.ini` 中其區段內的 `updates=0`）會讓該模組不被檢查。領頭模組替所有模組檢查，因此當它自己的開關關閉時，該遊戲中什麼都不檢查。

## 發布版本（維護者）

只需一次：`powershell -File scripts\sign-update.ps1 -NewKey`。它把私密金鑰保存到 `%USERPROFILE%\update-key.json`（若設定了 `UPDATE_KEY_FILE`，則儲存到它指定的檔案），並印出用於 `src/features/update/config.h` 的公開金鑰。請備份私密金鑰，且不要放入任何儲存庫。如果遺失，已安裝的複本將永遠無法再更新，因為它們只信任舊的公開金鑰。

每次發布：

1. 在 `src/features/update/config.h` 中設定 `kVersion` 並執行 `build.bat`。
2. 執行 `powershell -File scripts\sign-update.ps1 -Name "Vice Patch" -Version <version> -Files build\dist\VicePatch.dll -Out dist`，用 `-Notes` 加入版本說明：一段文字，或 `@{ en = '...'; 'pt-BR' = '...' }` 每種語言一段。文字表只有在從 PowerShell 提示字元執行指令碼時（`.\scripts\sign-update.ps1 ...`）才有效，透過 `powershell -File` 執行會把它變成字串。
3. 像以前一樣製作 `VicePatch.zip`。
4. 用標籤 `v<version>` 建立發行版本，並上傳 `VicePatch.zip`、`update.json`、`update.json.sig` 與 `VicePatch.dll.upd`。

發行版本不能標記為預先發行：GitHub 的「latest」會略過它們，而 DLL 讀取 `releases/latest`。

## 將模組功能加到其他模組

複製 `src/shared/update/`，用模組的名稱、儲存庫、版本、資料夾、檔案清單與公開金鑰呼叫 `update::start`（在遊戲啟動後從模組的 `start` 掛鉤呼叫），並從模組自己的迴圈驅動頁面（見 `src/features/update/update_feature.cpp`）。此功能不做任何繪製。只顯示領頭模組的頁面，因此其他模組不需要自己的畫面。

## 檢查

`test.bat` 建置並執行 `tests\update_test.cpp`：版本、JSON 讀取器、雜湊與簽章、包括已載入 DLL 在內的檔案取代、失敗時復原、領頭選舉、依語言選擇版本說明。

要在沒有發行版本的情況下在遊戲中試用畫面，請在 `build.bat` 之前用 `set CL=-DVP_UPDATE_FAKE` 建置。該版本假裝兩個模組有更新，安裝耗時五秒，一個成功一個失敗。刪除 `hexabyss-update.ini` 即可在選擇稍後或提議過星號之後再次看到頁面。
