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

游戏语言从游戏自身暂停菜单的文字中读取，因此“退出游戏”行及其确认问题跟随游戏中设置的语言。

## 退出游戏

暂停菜单没有退出游戏的方法。此功能在列表末尾、Mods 之后添加一行。

- 从 Mods 向下或从地图向上移动即可选中，可用十字键、摇杆或方向键。点击也可以。
- 游戏自身的高亮会离开原来的行，因此只有一行看起来被选中。
- 确认后会弹出与游戏存档和读档提示风格一致的问题。“是”像关闭按钮一样关闭游戏窗口；“否”返回菜单。
- 按键提示根据你最后使用的设备显示 Xbox 字母、PlayStation 图形或键盘按键。
- 问题显示期间游戏收不到输入，因此回答时不会同时按到菜单中的按钮。

详情：[src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.zh-CN.md)。

## 跳过开场

游戏开场是一个深色画面并等待按键。补丁从游戏内存得知该开场正在显示，并替你按下按钮，优先使用手柄，备用为 Shift。跳过后，游戏显示你所用设备（PlayStation 或 Xbox 手柄）的按键提示。

详情：[src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.zh-CN.md)。

## 手柄指针

用手柄游玩时鼠标指针仍停留在屏幕上。手柄第一次输入时它会隐藏，键盘或鼠标第一次输入时重新出现。在标题画面上无论使用哪种设备它都保持隐藏。

详情：[src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.zh-CN.md)。

## Mods 页面

暂停菜单末尾，“Mods”行位于“退出游戏”上方。确认（或点击）会打开一个仿照游戏设置页面制作的页面：顶部的标签页是各模组，左侧的行是所选模组的设置，右侧是所选行的说明。

- 上下在行间移动，左右改变数值（按住会连续变化），肩键或 Q 和 E 切换模组，X 键或按钮将该行恢复默认，返回键关闭页面。
- 所有内容也都可以点击。页面有游戏风格的滑块、开关、选项和单选按钮。
- Vice Patch 的标签页有屏幕滤镜，下面是“启动时检查更新”（更新）。选择保存在 `hexabyss-update.ini` 中，如果你喜欢手动编辑，文件中每项都有注释说明。
- 页面使用游戏语言，打开时覆盖暂停菜单；在此期间游戏收不到输入。

详情：[src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.zh-CN.md)。

## 屏幕滤镜

游戏在屏幕边缘和顶部加了暗角，在画面上加了暖调的黄绿色，部分效果中还有胶片颗粒、镜头色散与畸变，以及炎热地面上的热浪。每项在 Mods 页面的 Vice Patch 标签页中都有一个滑块：0 表示去掉，10 保持游戏原样（默认）。选择会被记住。

详情：[src/features/filters/README.md](../../../src/features/filters/docs/README.zh-CN.md)。
