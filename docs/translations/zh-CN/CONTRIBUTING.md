# 参与贡献

[English](../../../CONTRIBUTING.md) · [Português (Brasil)](../pt-BR/CONTRIBUTING.md) · [Português (Portugal)](../pt-PT/CONTRIBUTING.md) · [Español (España)](../es-ES/CONTRIBUTING.md) · [Español (México)](../es-MX/CONTRIBUTING.md) · [Français](../fr-FR/CONTRIBUTING.md) · [Deutsch](../de-DE/CONTRIBUTING.md) · [Italiano](../it-IT/CONTRIBUTING.md) · [Polski](../pl-PL/CONTRIBUTING.md) · [Русский](../ru-RU/CONTRIBUTING.md) · [한국어](../ko-KR/CONTRIBUTING.md) · **简体中文** · [繁體中文](../zh-TW/CONTRIBUTING.md)

感谢你的帮助。Vice Patch 是一个 DLL，包含对游戏的修复和小型补充。每项修复都在自己的文件夹中，因此一次贡献通常就是一个文件夹加列表中的一行。

## 在游戏中发现了问题？

你不需要写代码。如果游戏表现异常而补丁可能修复它，请用“Fix or feature suggestion”表单[创建 issue](https://github.com/HexAbyss/vice-patch/issues/new/choose)。说明问题发生在游戏的什么地方、你看到了什么、原本期望什么。视频或截图很有帮助，如果与补丁有关，`VicePatch.log` 也很有用。

## 有修复方案？

请发送拉取请求。一项新修复就是 `src/features/<name>/` 下一个带 `README.md` 的文件夹，外加 `src/features.cpp` 中的一行。[docs/DEVELOPING.md](DEVELOPING.md) 说明代码的布局，下面的步骤涵盖其余部分。如果不确定想法是否合适，请先创建 issue 询问。

## 改动应该放在哪里

- **对游戏的修复或小型补充：** 放在这里，作为 `src/features/` 下的功能文件夹。
- **退出行的翻译：** 放在这里的 `src/features/exit-game/strings.cpp`。只有葡萄牙语（巴西）和英语与游戏自身文字核对过，因此欢迎以该语言玩游戏的母语使用者提出修正。

## 开始之前

1. 查看[未关闭的 issue](https://github.com/HexAbyss/vice-patch/issues)。如果没有你的想法，请新建一个并说明你打算做什么。
2. 在名为 `feat/...` 或 `fix/...` 的分支上工作。不要向 `main` 提交。
3. 让拉取请求保持小而专一。

## 每项改动都应遵守

- 仅限离线。这里的任何内容都不得涉及在线游戏。
- 一个 DLL，没有安装程序，用户无需额外文件。安装方式仍是“把一个文件复制到 `mods`”。
- 仓库中不放游戏文件、密钥或提取的资源。补丁运行时的截图可以。
- 每个功能有自己带 `README.md` 的文件夹。第二个功能需要的代码移到 `src/shared/`；在那之前留在该功能内。
- 代码、文档和提交信息用英语编写。

## 构建

需要 Visual Studio 或带“Desktop development with C++”的 Build Tools。在仓库文件夹中运行：

```
build.bat
```

它会生成 `build\dist\VicePatch.dll`。在游戏关闭时将其复制到 `mods` 文件夹，然后在游戏中试用你的改动。[docs/DEVELOPING.md](DEVELOPING.md) 解释代码的布局。

## 创建拉取请求

- 说明改了什么、为什么改，以及如何测试的。如果没有在游戏中运行，请说明。
- 用 `Closes #N` 关联它要关闭的 issue。
- 填写拉取请求模板。

由维护者审查并合并。请不要合并自己的拉取请求。

## 测试

一份好的测试报告和补丁一样有用。说明使用的游戏版本和启动器版本、做了什么、看到了什么，并附上 `VicePatch.log`（如果相关的是上一次运行，还要附上 `VicePatch.previous.log`）。

参与贡献即表示你同意按 [MIT 许可证](../../../LICENSE)发布你的作品，并遵守[行为准则](CODE_OF_CONDUCT.md)。
