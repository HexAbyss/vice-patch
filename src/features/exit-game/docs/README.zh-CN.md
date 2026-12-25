# exit-game

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · **简体中文** · [繁體中文](README.zh-TW.md)

在暂停菜单中添加两行“Mods”和“退出游戏”（按此顺序），并在关闭前弹出与游戏自带存档和读档提示风格一致的确认问题（屏幕底部的深色面板，带标题、粉色分隔线、一行文字以及是和否的按键提示）。全部使用游戏语言。

- 这两行就是游戏自身暂停列表里的行：由游戏用自己的代码创建，所以和其他行一样移动、高亮和滑入，支持手柄、键盘和鼠标。它们位于列表末尾，排在其他模组放在“设置”旁的行之后。在“退出游戏”上确认或点击会打开问题；在“Mods”上则打开 Mods 页面（`features/mods-menu`），该页面关闭前占有屏幕和输入。
- 每一行都是“设置”行的副本，在游戏读取列表描述时生成（`shared/pausehook.cpp`）。副本会得到一个列表中其他行都没有的名称，因为游戏按名称查找行的焦点；还会得到自己的标签，即游戏在文本表中查找的一个哈希值；对该查找的挂钩用游戏语言的文字回应这些哈希（`shared/texthook.cpp`），退出和游戏图标也是游戏自带的。这些行靠标签而不是列表中的位置与其他行区分，所以当其他模组在任意位置添加自己的行时仍然正确。对游戏命令分发器的挂钩会发现在这些行上按下的确认，并阻止它传给游戏。[PAUSE-MENU-ROWS.md](../../../../docs/translations/zh-CN/PAUSE-MENU-ROWS.md) 向其他模组说明了这一方法。
- 如果加载了自带暂停行的脚本扩展器，这两行会向它申请，而不是复制：游戏第六行之后的行由它来命名，它会把自己的名称盖到我们的行上（`shared/extenderrows.cpp`）。此时这两行位于它放置的位置，即紧接在“设置”之后；从第二次打开菜单起换上我们的图标；文字在游戏重启前保持申请时的内容。在这两行上按确认仍按原来的方式识别。如果扩展器拒绝申请，或这两行没有出现在列表中，则按上文所述复制我们自己的行。如果游戏显示的语言与启动器或系统的语言不同，会记录在 `hexabyss-update.ini` 中（`gameLanguage.<启动器语言>`），从下次启动起就用该语言申请这两行。
- 如果游戏版本不是提取地址时所用的版本，或某个挂钩失败，游戏中不做任何更改，这两行像以前一样由透明窗口绘制在游戏之上（`overlay.cpp`）：当我们的行被选中时，游戏自己的行会绘制为未选中（`shared/pausemenu.cpp`）。日志会说明正在使用哪种方式（`exit-game: the pause rows are ...`）。
- 是：手柄叉键 / Xbox A、Enter 或点击提示。它向游戏窗口发送 `WM_CLOSE`，该窗口一消失就结束进程；如果窗口仍在，则在 10 秒后结束。
- 否：手柄圆键 / Xbox B、Esc 或 Backspace，或点击提示。
- 提示根据最后使用的设备显示键盘按键、PlayStation 图形或 Xbox 字母（`shared/devices.cpp`）。使用手柄时，问题上方不显示指针。
- 语言来自 `shared/gamelang.cpp`，它在每次打开菜单时读取一次游戏暂停菜单的文字。如果什么都没找到，则使用系统语言。
- 当前选中的行从游戏内存读取（`pausemenu::selectedRow()`），所以无论是什么移动了选择都是正确的，行的标签说明它是否为这两行之一。
- 这些挂钩会接在其他模组已经挂在同一函数上的挂钩之后，多个模组在同一瞬间安装挂钩时也不会出错（`shared/hook.cpp`）。

问题显示期间，游戏收不到手柄或键盘输入（`shared/inputblock.cpp`），因此回答时不会同时在暂停菜单中触发返回或确认。回答过程中按住的按钮在松开前一直对游戏隐藏。

如果补丁的循环停顿四分之一秒，被隐藏的输入会自动交还给游戏（`inputblock::heartbeat()`），超过 100 毫秒的 tick 会记入日志。

限制：如果在此启动器中找不到输入表，日志会说明，游戏也会看到回答的输入。隐藏对按钮到达游戏的每条路径都有效：启动器的手柄表、SDL、XInput（包括 Steam 虚拟手柄）、键盘表、窗口和原始输入消息以及按键轮询，详见 `shared/inputblock.cpp`。

文件：`exit_game.cpp`（行为）、`overlay.cpp`（备用方式的绘制）、`strings.cpp`（文字；除经游戏核对的葡萄牙语和英语菜单项名称外，译文出自本项目而非游戏）。
