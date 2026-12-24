# mods-menu

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · **简体中文** · [繁體中文](README.zh-TW.md)

Mods 页面，从 `exit-game` 绘制在“退出游戏”上方的“Mods”行打开。它按照游戏自带的设置页面绘制（布局、颜色和控件是在 1080p 下从该页面测量的）：左上角是标题，下面是作为斜标签页的模组，左侧以行的形式列出所选模组的设置，右侧是所选行的说明，左下角是列表中的位置（“2 / 5”），右下角是按键提示。

- 它是覆盖整个游戏窗口的一个透明窗口，从不获取焦点（`page.cpp`）。打开期间，`inputblock::hold` 阻止手柄和键盘输入传给游戏。打开它的按键在松开之前不计。
- 行的类型：标题行开启一个分组；设置项可以是滑块（从 0 到上限，带数字）、开关（文字和胶囊按钮）、选项（当前项、“n / 总数”和箭头）或单选按钮（带圆点的圆圈）。禁用的行颜色较淡并被跳过。长列表会滚动，右侧有一条细滚动条。
- 按键：上下（十字键、摇杆、方向键、W 和 S）移动并首尾循环；左右（十字键、摇杆、方向键、A 和 D）改变数值，按住时连续变化；确认键切换开关、跳到选项的下一项或选中单选按钮；X（或手柄西侧按钮）将该行恢复默认；肩键或 Q 和 E 切换模组；Esc、Backspace 或返回键关闭。鼠标可以点击行、滑块轨道、箭头、标签页和提示。
- 标签页及其行在 `mods_menu.cpp` 中每个 tick 根据各模组自身的状态生成，所以在任何地方修改的数值都会立即显示。Vice Patch 的标签页有屏幕滤镜（`features/filters`），每项是从 0（关闭）到 10（游戏原样）的滑块，下面是“更新”标题和一个开关“启动时检查更新”。它对应 `hexabyss-update.ini` 的 `[Vice Patch]` 段中与滤镜并列的 `updates=`（1 开，0 关），在游戏启动时读取，所以更改从下次启动起生效。该文件用注释说明每项设置（`src/settings_layout.cpp`），在此修改的数值会保留其说明。
- 文字来自 `strings.cpp`，与退出行一样使用游戏语言。译文出自本项目。

试用控件：在 mods 文件夹中放一个名为 `vicepatch-preview.on` 的空文件并重启游戏。第二个标签页“Preview”会显示所有类型的行，它们有自己的状态且不会保存。

以后：其他模组也可以列出自己的标签页。目前只有 Vice Patch 有。
