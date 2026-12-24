# 安全性

[English](../../../SECURITY.md) · [Português (Brasil)](../pt-BR/SECURITY.md) · [Português (Portugal)](../pt-PT/SECURITY.md) · [Español (España)](../es-ES/SECURITY.md) · [Español (México)](../es-MX/SECURITY.md) · [Français](../fr-FR/SECURITY.md) · [Deutsch](../de-DE/SECURITY.md) · [Italiano](../it-IT/SECURITY.md) · [Polski](../pl-PL/SECURITY.md) · [Русский](../ru-RU/SECURITY.md) · [한국어](../ko-KR/SECURITY.md) · [简体中文](../zh-CN/SECURITY.md) · **繁體中文**

Vice Patch 是在遊戲處理程序內執行的 DLL，因此其中的缺陷可能影響重大。請私下回報。

## 回報方式

請在本儲存庫的 GitHub 頁面使用 **Security > Report a vulnerability**。請不要為此建立公開 issue。說明你發現了什麼、如何重現以及使用的版本。

維護者會盡快回覆，並告訴你打算如何處理。這是小型專案，因此沒有固定的回覆時間。

## 適用範圍

- 本儲存庫中的程式碼（`src/` 與建置指令碼）。
- DLL 對遊戲處理程序所做的事：讀寫的記憶體、注入的輸入以及繪製的視窗。

## 身為使用者保護自己

- 只從本儲存庫的發行版本下載，或自行建置。
- 只安裝你信任的其他模組。它們和本模組一樣在遊戲內執行。
- 本修補程式僅用於離線遊戲。
