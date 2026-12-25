# Contributing

**English** · [Português (Brasil)](docs/translations/pt-BR/CONTRIBUTING.md) · [Português (Portugal)](docs/translations/pt-PT/CONTRIBUTING.md) · [Español (España)](docs/translations/es-ES/CONTRIBUTING.md) · [Español (México)](docs/translations/es-MX/CONTRIBUTING.md) · [Français](docs/translations/fr-FR/CONTRIBUTING.md) · [Deutsch](docs/translations/de-DE/CONTRIBUTING.md) · [Italiano](docs/translations/it-IT/CONTRIBUTING.md) · [Polski](docs/translations/pl-PL/CONTRIBUTING.md) · [Русский](docs/translations/ru-RU/CONTRIBUTING.md) · [한국어](docs/translations/ko-KR/CONTRIBUTING.md) · [简体中文](docs/translations/zh-CN/CONTRIBUTING.md) · [繁體中文](docs/translations/zh-TW/CONTRIBUTING.md)

Thanks for helping. Vice Patch is one DLL with fixes and small additions for the game. Each fix lives in its own folder, so a contribution is usually one folder and one line in a list.

## Found something wrong in the game?

You do not need to write code. If the game misbehaves and the patch could fix it, [open an issue](https://github.com/HexAbyss/vice-patch/issues/new/choose) with the "Fix or feature suggestion" form. Say where in the game it happens, what you see and what you expected. A video or a screenshot helps, and so does `VicePatch.log` if the patch is involved.

## Have a fix?

Send a pull request. A new fix is a folder under `src/features/<name>/` with a `README.md`, plus one line in `src/features.cpp`. [docs/DEVELOPING.md](docs/DEVELOPING.md) shows how the code is laid out, and the steps below cover the rest. If you are not sure the idea fits, open an issue first and ask.

## Where a change belongs

- **A fix or small addition for the game:** here, as a feature folder under `src/features/`.
- **Translations of the exit row:** here, in `src/features/exit-game/strings.cpp`. Only Portuguese (Brazil) and English are checked against the game's own text, so a correction from a native speaker with the game in that language is welcome.

## Before you start

1. Look at the [open issues](https://github.com/HexAbyss/vice-patch/issues). If your idea is not there, open one and say what you plan to do.
2. Work on a branch named `feat/...` or `fix/...`. Do not commit to `main`.
3. Keep the pull request small and about one thing.

## What every change should respect

- Offline only. Nothing here may touch online play.
- One DLL, no installer, no extra files for the user. The install stays "copy one file to `mods`".
- No game files, keys or extracted assets in the repository. Screenshots of the patch at work are fine.
- A feature has its own folder with a `README.md`. Code that a second feature needs moves to `src/shared/`; until then it stays in the feature.
- Write the code, docs and commit messages in English.

## Building

You need Visual Studio or the Build Tools with "Desktop development with C++". From the repository folder:

```
build.bat
```

It makes `build\dist\VicePatch.dll`. Copy it to the `mods` folder with the game closed and try your change in the game. [docs/DEVELOPING.md](docs/DEVELOPING.md) explains the layout of the code.

## Opening the pull request

- Say what changed and why, and how you tried it. If you did not run it in the game, say so.
- Link the issue it closes with `Closes #N`.
- Fill in the pull request template.

A maintainer reviews and merges. Please do not merge your own pull request.

## Testing

A good test report is as useful as a patch. Say which game build and launcher version you used, what you did and what you saw, and attach `VicePatch.log` (and `VicePatch.previous.log` when the run in question was the one before).

By contributing you agree your work is released under the [MIT licence](LICENSE), and that you follow the [Code of Conduct](CODE_OF_CONDUCT.md).
