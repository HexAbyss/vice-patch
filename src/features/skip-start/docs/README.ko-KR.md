# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · **한국어** · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

게임은 아래에 두 가지 안내(계정 선택과 "Player")가 있는 어두운 화면으로 열리며, 플레이어가 버튼을 누르기 전까지 아무것도 하지 않습니다. 이 기능이 대신 버튼을 눌러 줍니다.

시작의 두 번째 단계에 속하므로 업데이트 페이지가 사라진 뒤에야 시작합니다(update 기능 참고). 시작 화면이 떠 있는지는 업데이트 기능도 쓰는 `shared/gamestart.cpp`로 압니다. 게임에는 첫 화면부터 버튼을 누를 때까지 보이는 HUD 요소가 있고, 패치는 그것이 보이는지를 게임 메모리에서 읽습니다(화면은 읽지 않으므로 모니터, GPU, 색에 좌우되지 않습니다). 보이는 동안 0.5초마다 버튼을 누르며 요소가 사라지면 멈춥니다(최대 120번). 게임은 시작 화면의 처음 몇 초, 약 7초 동안 버튼을 무시하므로 처음 누른 것은 아무 일도 하지 않고 이후의 한 번이 화면을 넘깁니다. 게임패드가 우선입니다. 게임이 패드에서 읽는 값에 A를 더합니다(`inputblock::press`). 게임패드가 없으면 `SendInput`으로 Shift를 보냅니다. 게임패드가 있으면 패드의 A만 쓰므로 게임이 패드 모드로 시작합니다. 화면이 떠 있는 동안에는 어떤 입력을 쓰든 마우스 포인터를 숨깁니다. 게임 창이 맨 앞에 있지 않거나 일시정지 메뉴가 열려 있으면 아무 일도 하지 않습니다.

게임의 버튼 안내는 `shared/devices.cpp`가 찾은 장치를 따릅니다. `shared/input.cpp`가 키보드, Xbox 또는 PlayStation 값을 런처가 마지막 입력 종류를 보관하는 바이트에 씁니다(`shared/lastinput.cpp`, 실행 중에 코드 패턴으로 찾습니다). 바이트를 찾지 못하면 로그에 남습니다.
