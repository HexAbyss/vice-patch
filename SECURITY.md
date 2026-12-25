# Security

**English** · [Português (Brasil)](docs/translations/pt-BR/SECURITY.md) · [Português (Portugal)](docs/translations/pt-PT/SECURITY.md) · [Español (España)](docs/translations/es-ES/SECURITY.md) · [Español (México)](docs/translations/es-MX/SECURITY.md) · [Français](docs/translations/fr-FR/SECURITY.md) · [Deutsch](docs/translations/de-DE/SECURITY.md) · [Italiano](docs/translations/it-IT/SECURITY.md) · [Polski](docs/translations/pl-PL/SECURITY.md) · [Русский](docs/translations/ru-RU/SECURITY.md) · [한국어](docs/translations/ko-KR/SECURITY.md) · [简体中文](docs/translations/zh-CN/SECURITY.md) · [繁體中文](docs/translations/zh-TW/SECURITY.md)

Vice Patch is a DLL that runs inside the game process, so a flaw in it can matter. Please report it privately.

## Reporting

Use **Security > Report a vulnerability** on this repository's GitHub page. Please do not open a public issue for it. Say what you found, how to reproduce it and which version you used.

A maintainer will answer as soon as they can, and will tell you what is planned. This is a small project, so there is no fixed response time.

## What is in scope

- Code in this repository (`src/` and the build script).
- What the DLL does to the game process: the memory it reads and writes, the input it injects, and the window it draws.

## Staying safe as a user

- Download only from this repository's releases or build it yourself.
- Only install other mods you trust. They run in the game like this one does.
- The patch is for offline play only.
