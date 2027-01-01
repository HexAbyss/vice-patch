# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · **简体中文** · [繁體中文](README.zh-TW.md)

游戏开场是一个深色画面，底部有两个按键提示（账户选择和“Player”），在玩家按下按钮前什么都不做。此功能替玩家按下按钮。

此功能在更新页面关闭后开始。它使用 `shared/gamestart.cpp` 检查标题画面的 HUD、窗口焦点和暂停状态。游戏在最初几秒忽略输入，因此只要标题画面还在，就每半秒重试一次，最多 120 次。该画面上指针保持隐藏。

当启动器的输入表可用且连接了手柄时，`inputblock::press` 会把 A 加到手柄读数中，让游戏以手柄模式启动。否则，此功能用 `SendInput` 按下 Shift。在加载了 TrueKeys 的原生启动器上，则改为按 Enter。TrueKeys 的标准菜单按键把 Enter 和鼠标左键映射为空格键，用于接受配置文件。自定义的 Enter 绑定可能改变这一行为。

键盘方式在发送按键前会确认游戏窗口仍在前台。按 Enter 前会等用户松开 Enter、Alt、Ctrl、Shift 和 Windows 键，以免触发快捷键。

用游戏生成自己的 Windows 程序的启动器，可能在任何玩家拿到手柄之前就自行跳过该画面，游戏随后可能提示手柄已断开。DLL 在加载时关闭这一行为（`src/main.cpp`），因此只有本功能跳过该画面。该启动器更快的首次加载也会随之关闭。

游戏自身的按键提示跟随 `shared/devices.cpp` 识别出的设备：`shared/input.cpp` 将其按键盘、Xbox 或 PlayStation 写入启动器保存最后输入类型的那个字节（`shared/lastinput.cpp`，运行时按代码特征查找）。如果找不到该字节，日志会说明。
