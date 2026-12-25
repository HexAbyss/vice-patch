# filters

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · **繁體中文**

移除遊戲的螢幕濾鏡：暗角、黃綠色調、底片顆粒、鏡頭效果（色散與畸變）與熱浪。每項保留遊戲原濾鏡的一部分，從 0（關閉）到 100（遊戲原樣，預設）。

- 遊戲的 timecycle 每個畫格給出一個浮點陣列，並在其上套用修正值。對該更新的掛鉤先執行遊戲自身的程式碼，再把濾鏡的每個值固定在中性值，或中性值加上遊戲給出值中保留的比例（`filters.cpp`）。因此只是減弱的濾鏡仍會隨天氣變化。
- 這些值透過其名稱的 joaat 雜湊在遊戲自身的名稱表中尋找（5 個濾鏡共 26 個值）。每個濾鏡的值列在 `kVars` 中。
- 位址取自支援的版本；安裝掛鉤前會檢查函式開頭的位元組，名稱表為空時不安裝掛鉤。不相符時濾鏡不起任何作用。其他模組已經掛鉤過的函式同樣適用：濾鏡的掛鉤放在它前面，兩者都會執行。
- 選擇保存在 `hexabyss-update.ini` 的 `[Vice Patch]` 區段：`vignette`、`colourFilter`、`filmGrain`、`lensEffects` 與 `heatHaze`，各為 0 到 100 的數字。每個值後面都有說明其作用的備註，所以可以手動編輯該檔案：修改數字後重新啟動遊戲，或使用 Mods 頁面的滑桿。
