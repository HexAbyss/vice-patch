# 支持

[English](../../../SUPPORT.md) · [Português (Brasil)](../pt-BR/SUPPORT.md) · [Português (Portugal)](../pt-PT/SUPPORT.md) · [Español (España)](../es-ES/SUPPORT.md) · [Español (México)](../es-MX/SUPPORT.md) · [Français](../fr-FR/SUPPORT.md) · [Deutsch](../de-DE/SUPPORT.md) · [Italiano](../it-IT/SUPPORT.md) · [Polski](../pl-PL/SUPPORT.md) · [Русский](../ru-RU/SUPPORT.md) · [한국어](../ko-KR/SUPPORT.md) · **简体中文** · [繁體中文](../zh-TW/SUPPORT.md)

## 出现问题时

1. 确认 `VicePatch.dll` 在 `mods` 文件夹中（在启动器中：**Mods > Open folder**），并且你是在复制之后启动游戏的。
2. 在启动器中查看 **Mods** 和 **Console**。模组应显示为已加载。
3. 打开 DLL 旁边的 `VicePatch.log`。它会说明找到的游戏版本以及暂停菜单的状态。如果版本无法识别，DLL 会有意什么都不做。
4. 替换 DLL 前请关闭游戏。游戏运行时 Windows 会锁定该文件。
5. 如果游戏崩溃、无法启动或看起来不对，请只用 Vice Patch 试一次：把其他模组全部从 `mods` 文件夹移走（放到别处），保留 `VicePatch.dll` 并启动游戏。如果正常，就把其他模组一个一个放回去，每次都启动游戏，直到问题再次出现。最后加回的那个就是与 Vice Patch 不兼容的模组。

## 仍未解决

创建[错误报告](https://github.com/HexAbyss/vice-patch/issues/new/choose)，并附上 `VicePatch.log`、启动器版本和 Vice Patch 版本。说明还使用了哪些模组，以及 `mods` 文件夹中只有 Vice Patch 时问题是否仍然出现（上面的第 5 步）。如果找到了不兼容的模组，请说出名字：这样才能为所有人修复。

## 其他问题

关于本补丁修复了什么或如何构建的问题，请发到 [issues](https://github.com/HexAbyss/vice-patch/issues)。
