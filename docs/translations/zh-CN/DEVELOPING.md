# 开发

[English](../../DEVELOPING.md) · [Português (Brasil)](../pt-BR/DEVELOPING.md) · [Português (Portugal)](../pt-PT/DEVELOPING.md) · [Español (España)](../es-ES/DEVELOPING.md) · [Español (México)](../es-MX/DEVELOPING.md) · [Français](../fr-FR/DEVELOPING.md) · [Deutsch](../de-DE/DEVELOPING.md) · [Italiano](../it-IT/DEVELOPING.md) · [Polski](../pl-PL/DEVELOPING.md) · [Русский](../ru-RU/DEVELOPING.md) · [한국어](../ko-KR/DEVELOPING.md) · **简体中文** · [繁體中文](../zh-TW/DEVELOPING.md)

## 布局

```
src
├── main.cpp          DLL 的入口和循环；不知道任何功能
├── features.cpp      功能列表，每行一个
├── features.h
├── shared            多个功能使用的代码
│   ├── devices.cpp
│   ├── diagnostic.cpp
│   ├── extenderrows.cpp
│   ├── feature.h
│   ├── game.cpp
│   ├── gamelang.cpp
│   ├── gamestart.cpp
│   ├── hook.cpp
│   ├── inifile.cpp
│   ├── input.cpp
│   ├── inputblock.cpp
│   ├── lastinput.cpp
│   ├── layered.h
│   ├── log.cpp
│   ├── pad.cpp
│   ├── palms.cpp
│   ├── palms_data.cpp
│   ├── pausehook.cpp
│   ├── pausemenu.cpp
│   ├── question.cpp
│   ├── settings.cpp
│   ├── texthook.cpp
│   ├── ui.cpp
│   ├── window.cpp
│   └── update        更新器：检查、下载、替换文件（不含绘制）
└── features          每项修复一个文件夹，各有自己的 README.md
    ├── exit-game
    ├── filters
    ├── mods-menu
    ├── pad-cursor
    ├── skip-start
    └── update
tests                 由 test.bat 运行的检查
scripts               sign-update.ps1，用于签名发行版
```

`main.cpp` 启动一个线程，对每个功能调用一次 `init`，然后循环调用其 `tick`。一个 `Feature` 由名称、`init`、`tick` 组成，并可选带 `start`、`busy` 和 `first` 标志（见 `src/shared/feature.h`）。游戏启动分为两个阶段：标记为 `first` 的功能在游戏启动后开始（`gamestart.cpp`），其余功能要等它们都不再 `busy` 时才开始。目前第一阶段是更新器和 pad cursor（指针在更新页面上必须保持隐藏）。游戏一启动就会找到它的输入并对游戏隐藏，使第一阶段的页面能阻止游戏对输入作出反应。

要添加一项修复，请创建 `src/features/<name>/`，编写一个 `Feature` 并加入 `src/features.cpp`。`build.bat` 单独编译每个文件夹，因此不同功能之间的文件名可以重复。“每个文件夹独立”的唯一例外是 `src/shared/update/`，`build.bat` 在单独一行中列出它。

## 共享代码

| 文件 | 提供的内容 |
|---|---|
| `game.cpp` | 从内存读取的游戏状态 |
| `window.cpp` | 查找游戏窗口以及判断它是否在最前 |
| `devices.cpp` | 最近一次真实输入的设备，由模组自行判断：键盘和鼠标通过低级挂钩，手柄通过 XInput 和 Windows.Gaming.Input（按厂商区分 PlayStation 与 Xbox） |
| `input.cpp` | 供按键提示和指针使用的最后输入设备（键盘鼠标还是手柄，以及哪种手柄），来自 `devices.cpp` |
| `pad.cpp` | 来自 SDL3 和 XInput 的手柄按钮，用于我们自己画面响应的按键 |
| `inputblock.cpp` | 在每条路径上对游戏隐藏输入（启动器的表、SDL、XInput、键盘消息和轮询），并向游戏读取的内容添加手柄按钮 |
| `pausehook.cpp` | 在游戏构建暂停列表时添加行，将它们与其他模组的行区分开，并察觉在其上的确认（方法见 [PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)） |
| `extenderrows.cpp` | 当加载了自带暂停行的脚本扩展器时，向它申请两个暂停行 |
| `texthook.cpp` | 游戏标签使用的自定义文字 |
| `pausemenu.cpp` | 哪一行暂停项被选中，以及（备用方式中）用游戏自身代码把某行画成未选中 |
| `gamelang.cpp` | 游戏中设置的语言，从暂停菜单文字读取 |
| `lastinput.cpp` | 表示最后使用哪类设备的字节：只写入，使游戏的按键提示跟随 `devices.cpp` 找到的设备 |
| `gamestart.cpp` | 游戏何时已启动（从游戏内存读取到开场的 HUD 组件显示），由此开始启动阶段，以及开场是否正在显示 |
| `settings.cpp` | 玩家的选择，保存在 mods 文件夹的 `hexabyss-update.ini` 中：语言、星标提议以及各模组的数值 |
| `inifile.cpp` | 排版该文件的一个段，每组设置上方有标题和说明，每个值后面有解释，便于手动编辑（值改变时 `setValue` 保留解释）；`src/settings_layout.cpp` 列出 Vice Patch 段的分组（在此保存新设置的功能需添加自己的分组），`main.cpp` 在启动时运行一次 |
| `ui.cpp` | 游戏的标题字体、底栏的提示以及响应它们的按键和按钮 |
| `question.cpp` | 游戏风格的提问面板及其答案，由退出游戏和更新器使用 |
| `layered.h` | 在游戏的 1080p 布局上放置透明窗口并在其中绘制 |
| `palms.cpp`, `palms_data.cpp` | 全屏页面的棕榈树剪影，来自两个蒙版 |
| `update/` | 查找更新的发行版、验证和替换文件，以及同一进程中的模组如何共享检查（见 [UPDATING.md](UPDATING.md)） |
| `hook.cpp`, `log.cpp` | 挂钩（包括在多个模组同时安装时挂到其他模组已挂钩的函数上）和日志 |

## 构建与试用

`build.bat` 生成 `build\dist\VicePatch.dll`。关闭游戏，将 DLL 复制到它的 `mods` 文件夹，启动游戏。日志是 DLL 旁的 `VicePatch.log`，上一次运行的日志是 `VicePatch.previous.log`。

`test.bat` 构建并运行检查，这些检查不需要游戏。

## 容易踩的坑

- `windows.h` 定义了 `near` 和 `small`；不要用它们作名称。
- 定义 `NOMINMAX`，并在 GDI+ 中使用 `std::min` 和 `std::max`。
- `__try` 只能用于没有需要展开的 C++ 对象的小函数。
- 游戏的内存布局来自某一个版本。如果找不到某个表，功能会记入日志且不做任何事。
- 其他模组会挂钩相同的函数，而且常在同一瞬间。请使用 `hook::installOrChain`，它读取一次开头字节且仅在未变化时写入，不要依赖挂钩的运行顺序。
- 添加到暂停列表的行靠标签查找，绝不靠在列表中的位置：其他模组也会在前后添加行。
