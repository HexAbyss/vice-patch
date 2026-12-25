# 更新

[English](../../UPDATING.md) · [Português (Brasil)](../pt-BR/UPDATING.md) · [Português (Portugal)](../pt-PT/UPDATING.md) · [Español (España)](../es-ES/UPDATING.md) · [Español (México)](../es-MX/UPDATING.md) · [Français](../fr-FR/UPDATING.md) · [Deutsch](../de-DE/UPDATING.md) · [Italiano](../it-IT/UPDATING.md) · [Polski](../pl-PL/UPDATING.md) · [Русский](../ru-RU/UPDATING.md) · [한국어](../ko-KR/UPDATING.md) · **简体中文** · [繁體中文](../zh-TW/UPDATING.md)

从 0.1.0-alpha 之后的版本起，DLL 可以在游戏内自行更新。它会先询问，并且从不重启游戏。

## 你看到的内容

游戏启动时，DLL 会在模组的其他任何部分运行之前查找更新的发行版。清单在游戏加载期间于后台获取，因此如果有页面，游戏开场一显示它就会出现。如果有更新，标题画面上会出现全屏页面，左侧是有更新的模组，右侧是所选模组的详情和版本说明。Skip-start 和其他修复会等你回答：

- **全部更新**下载新文件并放到位。安装时每个模组所在行显示进度条，之后显示对勾或感叹号，期间你可以在模组之间移动。完成后，**关闭游戏**会关闭游戏以便加载新版本，**继续游戏**则返回已经加载好的游戏。
- **稍后**关闭页面，一天内不再询问。

页面可以用键盘、手柄或鼠标操作，打开期间游戏看不到任何输入。左下角的语言标签条（左右方向键、手柄的 LB 和 RB，或点击）可切换页面语言。它以游戏语言开始，选择会被记住。

更新成功后，页面会提议一次在浏览器中打开仓库，方便你加星标。不会替你加任何东西：只打开页面。

在替换任何内容之前会检查文件，如果有任何失败，旧文件保持原样。

要关闭这一切，请从暂停菜单打开 Mods 页面，关闭“更新”下的“启动时检查更新”。下次启动游戏时生效，之后完全不发送任何请求：在建立任何连接之前就跳过检查。该开关是 `hexabyss-update.ini` 的 `[Vice Patch]` 段中的 `updates=0`，与模组的其他选择放在一起。你的选择（语言、每个模组的“稍后”、是否提议过星标）保存在同一文件夹的 `hexabyss-update.ini` 中。

唯一的请求发给 GitHub，因此 GitHub 能看到你的 IP 地址和一个通用客户端名称。不发送其他任何内容。

## 工作原理

1. 模组仓库的最新发行版包含 `update.json`（清单）和 `update.json.sig`。清单记录模组名称、版本、发行版标签、可选的版本说明，以及每个文件的名称、来源的发行版附件、SHA-256 和大小。版本说明是一段文字或每种语言一段（最多 16 种语言，长度以清单的 128 KiB 为限）；页面显示玩家语言的说明，否则显示同一语言的其他地区版本，再否则显示英语。每行可以用标记开头归入某个分组：`[new]`（新功能）、`[better]`（改进）、`[fix]`（修复）或 `[thanks]`（致谢）。页面自己用玩家语言写分组标题，只显示有内容的分组，说明过长时可滚动（方向键、十字键或摇杆，或鼠标滚轮）。没有标记的行作为普通文字显示在各分组上方。
2. DLL 下载这两个文件，用内置的公钥检查签名，如果未签名、不属于本模组或不比已安装版本新，则忽略该发行版。
3. 同意后下载每个文件，并将其大小和 SHA-256 与清单比较。
4. 在 Windows 上，已加载的 DLL 不能被覆盖或删除，但可以改名。因此 `VicePatch.dll` 变为 `VicePatch.dll.old`，新文件使用原名称，`.old` 在下次启动游戏时删除。如果任何步骤失败，已完成的步骤会撤销。

### 安全性

- 签名是对清单 SHA-256 的 ECDSA P-256 签名，使用 Windows 自带的加密功能验证。仅接管 GitHub 账户不足以分发更新：私钥保存在维护者的机器上，而不是 GitHub 上。
- 仅限 HTTPS，仅限 `github.com/<the mod's repository>/releases/`，文件名仅由字母、数字和 `. _ -` 组成且不含文件夹。
- 不高于已安装版本的版本会被忽略，因此旧的已签名清单无法让任何人回退。
- 如果 DLL 被改名，更新保持关闭，因为更新会在改名的文件旁留下第二份副本。

### 多个模组

带有此模块的模组在游戏内通过一个命名内存块（以进程命名）相互发现。最先启动的是领头模组：它检查所有已注册的模组，并显示一个列出全部更新的页面。其他模组只做注册。每个更新都用其所属模组的密钥验证。模组自己的开关（`hexabyss-update.ini` 中其段内的 `updates=0`）会让该模组不被检查。领头模组替所有模组检查，因此当它自己的开关关闭时，该游戏中什么都不检查。

## 发布版本（维护者）

只需一次：`powershell -File scripts\sign-update.ps1 -NewKey`。它把私钥保存到 `%USERPROFILE%\update-key.json`（若设置了 `UPDATE_KEY_FILE`，则保存到它指定的文件），并打印用于 `src/features/update/config.h` 的公钥。请备份私钥，并且不要放入任何仓库。如果丢失，已安装的副本将永远无法再更新，因为它们只信任旧的公钥。

每次发布：

1. 在 `src/features/update/config.h` 中设置 `kVersion` 并运行 `build.bat`。
2. 运行 `powershell -File scripts\sign-update.ps1 -Name "Vice Patch" -Version <version> -Files build\dist\VicePatch.dll -Out dist`，用 `-Notes` 添加版本说明：一段文字，或 `@{ en = '...'; 'pt-BR' = '...' }` 每种语言一段。文字表只有在从 PowerShell 提示符运行脚本时（`.\scripts\sign-update.ps1 ...`）才有效，通过 `powershell -File` 运行会把它变成字符串。
3. 像以前一样制作 `VicePatch.zip`。
4. 用标签 `v<version>` 创建发行版，并上传 `VicePatch.zip`、`update.json`、`update.json.sig` 和 `VicePatch.dll.upd`。

发行版不能标记为预发布：GitHub 的“latest”会跳过它们，而 DLL 读取 `releases/latest`。

## 将模块添加到其他模组

复制 `src/shared/update/`，用模组的名称、仓库、版本、文件夹、文件列表和公钥调用 `update::start`（在游戏启动后从模组的 `start` 挂钩调用），并从模组自己的循环驱动页面（见 `src/features/update/update_feature.cpp`）。该模块不做任何绘制。只显示领头模组的页面，因此其他模组不需要自己的画面。

## 检查

`test.bat` 构建并运行 `tests\update_test.cpp`：版本、JSON 读取器、哈希和签名、包括已加载 DLL 在内的文件替换、失败时撤销、领头选举、按语言选择版本说明。

要在没有发行版的情况下在游戏中试用画面，请在 `build.bat` 之前用 `set CL=-DVP_UPDATE_FAKE` 构建。该版本假装两个模组有更新，安装耗时五秒，一个成功一个失败。删除 `hexabyss-update.ini` 即可在选择稍后或提议过星标之后再次看到页面。
