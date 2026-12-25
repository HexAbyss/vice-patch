# pad-cursor

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · **한국어** · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

게임패드를 쓰는 동안에도 마우스 포인터가 화면에 남습니다. 이 기능은 게임이 안내를 게임패드와 키보드 사이에서 이미 바꾸는 것처럼, 게임패드의 첫 입력에 포인터를 숨기고 키보드나 마우스의 첫 입력에 다시 보여 줍니다.

- 장치는 `shared/devices.cpp`에서 가져옵니다. 이 코드는 실제 입력을 직접 지켜봅니다. 키보드와 마우스는 저수준 훅으로(런처가 지도에서 스틱으로 만드는 마우스처럼 다른 프로그램이 주입한 입력은 세지 않습니다), 게임패드는 XInput과 Windows.Gaming.Input으로 확인합니다. 마지막 실제 입력이 게임패드면 포인터를 숨기고, 키보드나 마우스면 보여 줍니다(`shared/input.cpp`).
- 다른 기능은 `input::hidePointer`로 포인터를 강제로 숨길 수 있습니다(skip-start는 타이틀 화면에서 그렇게 합니다).
- 포인터는 게임 창 스레드의 훅이 `WM_SETCURSOR`마다 없음으로 설정합니다(`pad_cursor.cpp`).
