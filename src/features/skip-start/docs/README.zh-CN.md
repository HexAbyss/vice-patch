# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · **简体中文** · [繁體中文](README.zh-TW.md)

游戏开场是一个深色画面，底部有两个按键提示（账户选择和“Player”），在玩家按下按钮前什么都不做。此功能替玩家按下按钮。

它属于启动过程的第二个阶段，所以要等更新页面消失后才开始（见 update 功能）。它通过 `shared/gamestart.cpp` 得知开场画面正在显示，更新功能也使用它：游戏有一个 HUD 组件，从第一幅画面一直显示到按下按钮为止，补丁从游戏内存读取它是否显示（不从屏幕读取任何内容，所以与显示器、显卡和颜色无关）。只要它还在显示，就每半秒按一次按钮，直到组件消失（最多 120 次）。游戏在开场的最初几秒（大约七秒）忽略按钮，所以前几次按下没有效果，之后的某一次会通过画面。手柄优先：它的 A 键会加到游戏从手柄读取的内容中（`inputblock::press`）。没有手柄时，用 `SendInput` 发送 Shift；有手柄时只使用手柄的 A，这样游戏以手柄模式启动。画面显示期间无论使用哪种输入，鼠标指针都保持隐藏。游戏窗口不在前台或暂停菜单打开时，什么都不会发生。

游戏自身的按键提示跟随 `shared/devices.cpp` 识别出的设备：`shared/input.cpp` 将其按键盘、Xbox 或 PlayStation 写入启动器保存最后输入类型的那个字节（`shared/lastinput.cpp`，运行时按代码特征查找）。如果找不到该字节，日志会说明。
