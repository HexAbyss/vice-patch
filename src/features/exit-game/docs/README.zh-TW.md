# exit-game

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · **繁體中文**

在暫停選單中加入兩列「Mods」與「離開遊戲」（依此順序），並在關閉前顯示與遊戲內建存檔和讀檔提示風格一致的確認問題（畫面底部的深色面板，含標題、粉紅色分隔線、一行文字以及是與否的按鍵提示）。全部使用遊戲語言。

- 這兩列就是遊戲自身暫停清單裡的列：由遊戲用自己的程式碼建立，所以和其他列一樣移動、反白與滑入，支援手把、鍵盤與滑鼠。它們位於清單末端，排在其他模組放在「設定」旁的列之後。在「離開遊戲」上確認或點擊會開啟問題；在「Mods」上則開啟 Mods 頁面（`features/mods-menu`），該頁面關閉前佔有畫面與輸入。
- 每一列都是「設定」列的複本，在遊戲讀取清單描述時產生（`shared/pausehook.cpp`）。複本會得到清單中其他列都沒有的名稱，因為遊戲依名稱尋找列的焦點；還會得到自己的標籤，即遊戲在文字表中查詢的一個雜湊值；對該查詢的掛鉤用遊戲語言的文字回應這些雜湊（`shared/texthook.cpp`），離開與遊戲圖示也是遊戲內建的。這些列靠標籤而非清單中的位置與其他列區分，所以當其他模組在任意位置加入自己的列時仍然正確。對遊戲指令分派器的掛鉤會發現在這些列上按下的確認，並阻止它傳給遊戲。[PAUSE-MENU-ROWS.md](../../../../docs/translations/zh-TW/PAUSE-MENU-ROWS.md) 向其他模組說明了這個方法。
- 如果載入了自帶暫停列的指令碼擴充器，這兩列會向它要求，而不是複製：遊戲第六列之後的列由它來命名，它會把自己的名稱蓋到我們的列上（`shared/extenderrows.cpp`）。此時這兩列位於它放置的位置，即緊接在「設定」之後；換上我們的圖示；文字在遊戲重新啟動前保持要求時的內容。在這兩列上按確認仍照原本的方式辨識。如果擴充器拒絕要求，或這兩列沒有出現在清單中，則依上文所述複製我們自己的列。如果遊戲顯示的語言與啟動器或系統的語言不同，會記錄在 `hexabyss-update.ini` 中（`gameLanguage.<啟動器語言>`），從下次啟動起就用該語言要求這兩列。
- 如果遊戲版本不是取得位址時所用的版本，或某個掛鉤失敗，遊戲中不做任何變更，這兩列會像以前一樣由透明視窗繪製在遊戲之上（`overlay.cpp`）：當我們的列被選取時，遊戲自己的列會繪製為未選取（`shared/pausemenu.cpp`）。記錄檔會說明正在使用哪種方式（`exit-game: the pause rows are ...`）。
- 是：手把叉鍵 / Xbox A、Enter 或點擊提示。它向遊戲視窗傳送 `WM_CLOSE`，該視窗一消失就結束處理程序；如果視窗仍在，則在 10 秒後結束。
- 否：手把圓鍵 / Xbox B、Esc 或 Backspace，或點擊提示。
- 提示依最後使用的裝置顯示鍵盤按鍵、PlayStation 圖形或 Xbox 字母（`shared/devices.cpp`）。使用手把時，問題上方不顯示指標。
- 語言來自 `shared/gamelang.cpp`，它在每次開啟選單時讀取一次遊戲暫停選單的文字。如果什麼都沒找到，就使用系統語言。
- 目前選取的列從遊戲記憶體讀取（`pausemenu::selectedRow()`），所以無論是什麼移動了選取都是正確的，列的標籤說明它是否為這兩列之一。
- 這些掛鉤會接在其他模組已掛在同一函式上的掛鉤之後，多個模組在同一瞬間安裝掛鉤時也不會出錯（`shared/hook.cpp`）。

問題顯示期間，遊戲收不到手把或鍵盤輸入（`shared/inputblock.cpp`），因此回答時不會同時在暫停選單中觸發返回或確認。回答過程中按住的按鈕在放開前一直對遊戲隱藏。

如果修補程式的迴圈停頓四分之一秒，被隱藏的輸入會自動交還給遊戲（`inputblock::heartbeat()`），超過 100 毫秒的 tick 會記入記錄檔。

限制：如果在此啟動器中找不到輸入表，記錄檔會說明，遊戲也會看到回答的輸入。隱藏對按鈕到達遊戲的每條路徑都有效：啟動器的手把表、SDL、XInput（包含 Steam 虛擬手把）、鍵盤表、視窗與原始輸入訊息以及按鍵輪詢，詳見 `shared/inputblock.cpp`。

檔案：`exit_game.cpp`（行為）、`overlay.cpp`（備用方式的繪製）、`strings.cpp`（文字；除經遊戲核對的葡萄牙語與英語選單項目名稱外，譯文出自本專案而非遊戲）。
