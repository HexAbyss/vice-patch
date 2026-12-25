# filters

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · **简体中文** · [繁體中文](README.zh-TW.md)

去掉游戏的屏幕滤镜：暗角、黄绿色调、胶片颗粒、镜头效果（色散和畸变）和热浪。每项保留游戏原滤镜的一部分，从 0（关闭）到 100（游戏原样，默认）。

- 游戏的 timecycle 每帧给出一个浮点数组，并在其上应用修正值。对该更新的挂钩先运行游戏自身的代码，然后把滤镜的每个值固定在中性值，或中性值加上游戏给出值中保留的比例（`filters.cpp`）。因此只是减弱的滤镜仍然会随天气变化。
- 这些值通过其名称的 joaat 哈希在游戏自身的名称表中查找（5 个滤镜共 26 个值）。每个滤镜的值列在 `kVars` 中。
- 地址取自受支持的版本；安装挂钩前会检查函数开头的字节，名称表为空时不安装挂钩。不匹配时滤镜不起任何作用。其他模组已经挂钩过的函数同样适用：滤镜的挂钩放在它前面，两者都会执行。
- 选择保存在 `hexabyss-update.ini` 的 `[Vice Patch]` 段中：`vignette`、`colourFilter`、`filmGrain`、`lensEffects` 和 `heatHaze`，各为 0 到 100 的数字。每个值后面都有说明其作用的备注，所以可以手动编辑该文件：修改数字后重启游戏，或使用 Mods 页面的滑块。
