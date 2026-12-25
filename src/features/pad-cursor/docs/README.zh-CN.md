# pad-cursor

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · **简体中文** · [繁體中文](README.zh-TW.md)

使用手柄时鼠标指针仍停留在屏幕上。此功能在手柄第一次输入时隐藏指针，在键盘或鼠标第一次输入时重新显示，就像游戏本来就会在手柄和键盘之间切换按键提示一样。

- 设备来自 `shared/devices.cpp`，它直接监视真实输入：通过低级挂钩监视键盘和鼠标（其他程序注入的输入不计，例如启动器在地图上用摇杆生成的鼠标），通过 XInput 和 Windows.Gaming.Input 监视手柄。最近一次真实输入来自手柄时隐藏指针，来自键盘或鼠标时显示指针（`shared/input.cpp`）。
- 其他功能可以用 `input::hidePointer` 强制隐藏指针（skip-start 在标题画面就是这样做的）。
- 指针由游戏窗口线程上的挂钩在每次 `WM_SETCURSOR` 之后设为无（`pad_cursor.cpp`）。
