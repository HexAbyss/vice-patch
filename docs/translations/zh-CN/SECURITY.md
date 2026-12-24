# 安全

[English](../../../SECURITY.md) · [Português (Brasil)](../pt-BR/SECURITY.md) · [Português (Portugal)](../pt-PT/SECURITY.md) · [Español (España)](../es-ES/SECURITY.md) · [Español (México)](../es-MX/SECURITY.md) · [Français](../fr-FR/SECURITY.md) · [Deutsch](../de-DE/SECURITY.md) · [Italiano](../it-IT/SECURITY.md) · [Polski](../pl-PL/SECURITY.md) · [Русский](../ru-RU/SECURITY.md) · [한국어](../ko-KR/SECURITY.md) · **简体中文** · [繁體中文](../zh-TW/SECURITY.md)

Vice Patch 是运行在游戏进程内的 DLL，因此其中的缺陷可能影响重大。请私下报告。

## 报告方式

请在本仓库的 GitHub 页面使用 **Security > Report a vulnerability**。请不要为此创建公开 issue。说明你发现了什么、如何复现以及使用的版本。

维护者会尽快回复，并告诉你计划如何处理。这是一个小项目，因此没有固定的回复时间。

## 适用范围

- 本仓库中的代码（`src/` 和构建脚本）。
- DLL 对游戏进程所做的事：读写的内存、注入的输入以及绘制的窗口。

## 作为用户保护自己

- 只从本仓库的发行版下载，或自行构建。
- 只安装你信任的其他模组。它们和本模组一样在游戏内运行。
- 本补丁仅用于离线游戏。
