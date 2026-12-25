# pad-cursor

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · **繁體中文**

使用手把時滑鼠指標仍停留在畫面上。此功能在手把第一次輸入時隱藏指標，在鍵盤或滑鼠第一次輸入時重新顯示，就像遊戲本來就會在手把與鍵盤之間切換按鍵提示一樣。

- 裝置來自 `shared/devices.cpp`，它直接監看真實輸入：透過低階掛鉤監看鍵盤與滑鼠（其他程式注入的輸入不計，例如啟動器在地圖上用搖桿產生的滑鼠），透過 XInput 與 Windows.Gaming.Input 監看手把。最近一次真實輸入來自手把時隱藏指標，來自鍵盤或滑鼠時顯示指標（`shared/input.cpp`）。
- 其他功能可以用 `input::hidePointer` 強制隱藏指標（skip-start 在標題畫面就是這樣做的）。
- 指標由遊戲視窗執行緒上的掛鉤在每次 `WM_SETCURSOR` 之後設為無（`pad_cursor.cpp`）。
