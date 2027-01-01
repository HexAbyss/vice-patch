# 功能

[English](../../FEATURES.md) · [Português (Brasil)](../pt-BR/FEATURES.md) · [Português (Portugal)](../pt-PT/FEATURES.md) · [Español (España)](../es-ES/FEATURES.md) · [Español (México)](../es-MX/FEATURES.md) · [Français](../fr-FR/FEATURES.md) · [Deutsch](../de-DE/FEATURES.md) · [Italiano](../it-IT/FEATURES.md) · [Polski](../pl-PL/FEATURES.md) · [Русский](../ru-RU/FEATURES.md) · [한국어](../ko-KR/FEATURES.md) · **简体中文** · [繁體中文](../zh-TW/FEATURES.md)

Vice Patch 的全部功能，每项一节。每个功能在 `src/features/` 下的文件夹中还有一份 README，说明其工作细节。

| 功能 | 作用 |
|---|---|
| [退出游戏](#退出游戏) | 暂停菜单末尾的“退出游戏”行 |
| [Mods 页面](#mods-页面) | 退出行上方的“Mods”行，以及包含各模组设置的页面 |
| [屏幕滤镜](#屏幕滤镜) | 去掉游戏的暗角、色调、颗粒、镜头效果和热浪 |
| [跳过开场](#跳过开场) | 自动通过深色标题画面 |
| [手柄指针](#手柄指针) | 使用手柄时隐藏鼠标指针 |
| [振动](#振动) | 手柄对你在 Vice Patch 界面上的操作作出反馈 |

模组读取游戏设置的语言，因此“退出游戏”行及其退出画面会使用该语言。如果读不到这项设置，则根据暂停菜单中的文字判断语言。

## 退出游戏

暂停菜单没有退出游戏的方法。此功能在列表末尾、Mods 之后添加一行。

- 从 Mods 向下或从地图向上移动即可选中，可用十字键、摇杆或方向键。点击也可以。
- 游戏自身的高亮会离开原来的行，因此只有一行看起来被选中。
- 确认后会打开游戏自带的全屏提示，包含“保存并退出”、“取消”和“不保存退出”。最后一项需要长按，轻按不会有任何反应。“取消”返回暂停菜单，退出时会像关闭按钮一样关闭游戏窗口。
- “保存并退出”只有在磁盘上核实了新存档后才关闭游戏；如果找不到存档文件夹，则在游戏完成保存后关闭。如果无法确认保存，游戏保持打开，画面会提供重试、取消或不保存退出。
- 当无法使用游戏的画面时，Vice Patch 会改为绘制自己的“是/否”提问。它的按键提示根据你最后使用的设备显示 Xbox 字母、PlayStation 图形或键盘按键，显示期间游戏收不到输入。

详情：[src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.zh-CN.md)。

## 跳过开场

游戏开场是一个深色画面并等待按键。补丁从游戏内存得知该开场正在显示，并替你按下按钮，优先使用手柄，备用为按键：Shift，在带 TrueKeys 的原生启动器上则是 Enter。跳过后，游戏显示你所用设备（PlayStation 或 Xbox 手柄）的按键提示。

详情：[src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.zh-CN.md)。

## 手柄指针

用手柄游玩时鼠标指针仍停留在屏幕上。手柄第一次输入时它会隐藏，键盘或鼠标第一次输入时重新出现。在标题画面上无论使用哪种设备它都保持隐藏。

详情：[src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.zh-CN.md)。

## Mods 页面

暂停菜单末尾，“Mods”行位于“退出游戏”上方。确认（或点击）会打开游戏自带的设置画面，里面只有一个标签页 Vice Patch：屏幕滤镜，下面是“启动时检查更新”（更新）。

- 这个画面由游戏像其他设置一样绘制和操作，包括所选行的说明和按键提示。文字使用游戏语言。
- 游戏的恢复默认按键恢复所选行，全部恢复按键恢复所有行：滤镜为 10（游戏原样），更新检查开启。游戏自身的设置不受影响。
- 选择会立即保存到 `hexabyss-update.ini`，如果你喜欢手动编辑，文件中每项都有注释说明。
- 当无法使用游戏画面时（例如游戏更新之后），Vice Patch 会用同样的风格绘制自己的页面，设置相同。在该页面上，肩键或 Q 和 E 切换模组，X 键或按钮将该行恢复默认，返回键关闭页面。

详情：[src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.zh-CN.md)。

## 屏幕滤镜

游戏在屏幕边缘和顶部加了暗角，在画面上加了暖调的黄绿色，部分效果中还有胶片颗粒、镜头色散与畸变，以及炎热地面上的热浪。每项在 Mods 页面的 Vice Patch 标签页中都有一个滑块：0 表示去掉，10 保持游戏原样（默认）。选择会被记住。

详情：[src/features/filters/README.md](../../../src/features/filters/docs/README.zh-CN.md)。

## 振动

使用手柄游玩时，Vice Patch 自带的界面会用马达的短促振动作出反馈。

- Mods 页面（由模组自己绘制时）：打开时、每次在行间移动、每次改变数值以及返回时振动一次。L1（LB）在手柄左侧感受到，R1（RB）在右侧。
- 退出游戏：退出画面打开时和每次选择时振动，无法确认保存时再振动一次。
- 更新页面：出现时振动两下，每次选择振动一下，结束时再振动一次，表明更新是否成功。
- 使用键盘和鼠标时手柄不会振动，也没有关闭振动的设置。
- 面向 Xbox 手柄、DualSense、DualSense Edge 和 DualShock 4，支持 USB 或蓝牙连接。目前只在通过 USB 连接的 DualSense 上试过。

详情：[DEVELOPING.md](DEVELOPING.md)。
