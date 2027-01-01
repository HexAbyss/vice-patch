# Vice Patch

一个 DLL 里的修复和小功能。可以把它看作非官方补丁：每项修复都有自己的文件夹，可以单独阅读。

![Vice Patch](../../../art/vice-patch-banner.png)

[English](../../../README.md) · [Português (Brasil)](../pt-BR/README.md) · [Português (Portugal)](../pt-PT/README.md) · [Español (España)](../es-ES/README.md) · [Español (México)](../es-MX/README.md) · [Français](../fr-FR/README.md) · [Deutsch](../de-DE/README.md) · [Italiano](../it-IT/README.md) · [Polski](../pl-PL/README.md) · [Русский](../ru-RU/README.md) · [한국어](../ko-KR/README.md) · **简体中文** · [繁體中文](../zh-TW/README.md)

## 安装

1. 下载 [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip)。
2. 解压到 `mods` 文件夹（在启动器中：**Mods > Open folder**）。压缩包顶层就是 `VicePatch.dll` 和许可证，直接解压到 `mods` 即可。
3. 启动游戏。

不需要安装程序，不需要命令行，也不需要额外的文件夹。要卸载，删除 `VicePatch.dll`。

以后的版本可以自行更新：DLL 在游戏启动时检查新版本，游戏加载完成后会显示一个全屏页面，安装任何内容前都会先询问。要关闭此功能，请在暂停菜单的 Mods 页面中，关闭“更新”下的“启动时检查更新”；之后不会发出任何请求。详情见 [docs/UPDATING.md](UPDATING.md)。

## 功能

- **退出游戏：** 在暂停菜单末尾添加“退出游戏”一行，使用游戏语言，点击后打开游戏自带的画面，可选择保存并退出、取消或长按不保存退出。当启动器提供其数据文件夹时，“保存并退出”会先确认其中出现了新的自动存档，然后再关闭。
- **Mods 页面：** “退出游戏”上方的“Mods”行会打开游戏自带的设置画面，其中有 Vice Patch 标签页，可以去掉游戏的屏幕滤镜，并带有更新检查开关。
- **屏幕滤镜：** 暗角、黄绿色调、胶片颗粒、镜头效果和热浪，都可以在 Mods 页面中减弱或关闭。
- **跳过开场：** 自动通过黑暗的标题画面。在加载了 TrueKeys 的原生启动器上，键盘备用方式会按 Enter 接受配置文件。可用的手柄仍然优先。
- **手柄光标：** 使用手柄游玩时，鼠标指针不再出现在游戏中。一旦使用键盘或鼠标，它会重新出现。
- **振动：** 使用手柄时，模组自带的界面会对每次移动和选择给出一次短促的振动。
- **更新：** 有新版本时，游戏内的全屏页面会通知你，经你同意后安装。该页面有自己的语言切换。

[docs/FEATURES.md](FEATURES.md) 介绍了每一项功能。

Vice Patch 在添加 Mods 和退出游戏之前，会先确认暂停菜单里有设置这一行。这样，当由 Vice Patch 自己添加这些行时，商店里的说明和物品计数器不会重复出现。

Vice Patch 支持 Xbox 和 PlayStation（DualSense）手柄，也支持键盘和鼠标。PlayStation 手柄无需 Steam 即可在 Mods 和退出游戏两行之间移动：Vice Patch 直接从游戏读取的输入中获取。对于用游戏生成自己的 Windows 程序的启动器，也是如此。这类启动器还可能自行跳过标题画面，或添加自己的退出项。Vice Patch 在加载时关闭这两者，使它们各只发生一次。关闭前者时，启动器更快的首次加载也一并关闭。

## 日志

DLL 在自身旁边写入 `VicePatch.log`，并将上一次运行的日志保留为 `VicePatch.previous.log`。日志记录了识别到的版本和语言、暂停菜单的状态，以及以 `diagnostic:` 开头的行中的 Windows 版本、mods 文件夹中的文件（名称和大小）、游戏进程中加载的其他模块数量，其中有多少属于已知会挂钩游戏的类型。日志不记录文件夹名称、程序名称或其他个人数据，任何内容都不会离开你的电脑。报告问题时请附上日志，并说明你还在使用哪些模组。如果游戏崩溃或出现异常，请尝试在 `mods` 文件夹中只保留 `VicePatch.dll` 运行一次。如果正常，请把其他模组逐个放回，找出与它不兼容的那个并告诉我们。步骤见 [SUPPORT.md](SUPPORT.md)。

## 构建

安装带有“Desktop development with C++”的 Visual Studio 或 Build Tools，然后运行 `build.bat`。DLL 位于 `build\dist\VicePatch.dll`。代码说明见 [docs/DEVELOPING.md](DEVELOPING.md)。

想在暂停菜单中添加行的模组作者，可以参照 [docs/PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)，让不同模组的行协同工作。

## 参与贡献

在游戏里发现了问题？请提交 issue。知道如何修复？请发送 pull request。两者都欢迎，具体方法见 [CONTRIBUTING.md](CONTRIBUTING.md)。另请参阅 [SUPPORT.md](SUPPORT.md) 和 [SECURITY.md](SECURITY.md)。所有参与者都遵守[行为准则](CODE_OF_CONDUCT.md)。

## 许可证

MIT，见 [LICENSE](../../../LICENSE)。
