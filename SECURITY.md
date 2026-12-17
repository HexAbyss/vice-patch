# Security

Vice Patch is a DLL that runs inside the game process, so a flaw in it can matter. Please report it privately.

## Reporting

Use **Security > Report a vulnerability** on this repository's GitHub page. Please do not open a public issue for it. Say what you found, how to reproduce it and which version you used.

A maintainer will answer as soon as they can, and will tell you what is planned. This is a small project, so there is no fixed response time.

## What is in scope

- Code in this repository (`src/` and the build script).
- What the DLL does to the game process: the memory it reads and writes, the input it injects, and the window it draws.

Problems in Vodka itself belong at [skuza-oss/vodka](https://github.com/skuza-oss/vodka).

## Staying safe as a user

- Download only from this repository's releases or build it yourself.
- Only install other mods you trust. They run in the game like this one does.
- The patch is for offline play only.
