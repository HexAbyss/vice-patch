# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · **한국어** · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

게임은 아래에 두 가지 안내(계정 선택과 "Player")가 있는 어두운 화면으로 열리며, 플레이어가 버튼을 누르기 전까지 아무것도 하지 않습니다. 이 기능이 대신 버튼을 눌러 줍니다.

이 기능은 업데이트 페이지가 닫힌 뒤에 시작합니다. `shared/gamestart.cpp`로 타이틀 HUD, 창 포커스, 일시정지 상태를 확인합니다. 게임이 처음 몇 초 동안은 입력을 무시하므로 타이틀이 떠 있는 동안 0.5초마다 다시 시도하며 최대 120번까지 합니다. 그 화면에서는 포인터를 숨깁니다.

런처의 입력 테이블을 쓸 수 있고 게임패드가 연결되어 있으면 `inputblock::press`가 패드에서 읽는 값에 A를 더해 게임이 패드 모드로 시작합니다. 그렇지 않으면 `SendInput`으로 Shift를 누릅니다. TrueKeys가 로드된 네이티브 런처에서는 대신 Enter를 누릅니다. TrueKeys의 기본 메뉴 설정은 Enter와 왼쪽 클릭을 Space에 연결하며, Space가 프로필을 수락합니다. Enter를 따로 설정했다면 동작이 달라질 수 있습니다.

키보드 경로는 키를 보내기 전에 게임 창이 여전히 맨 앞에 있는지 확인합니다. Enter는 단축키가 실행되지 않도록 Enter, Alt, Ctrl, Shift, Windows 키에서 손을 뗄 때까지 기다립니다.

게임으로 자체 Windows 프로그램을 만드는 런처는 어떤 플레이어도 패드를 잡기 전에 이 화면을 스스로 넘길 수 있고, 그러면 게임이 컨트롤러 연결이 끊겼다고 표시할 수 있습니다. DLL은 로드될 때 이를 끄므로(`src/main.cpp`) 이 기능만 화면을 넘깁니다. 그 런처의 더 빠른 첫 로딩도 함께 꺼집니다.

게임의 버튼 안내는 `shared/devices.cpp`가 찾은 장치를 따릅니다. `shared/input.cpp`가 키보드, Xbox 또는 PlayStation 값을 런처가 마지막 입력 종류를 보관하는 바이트에 씁니다(`shared/lastinput.cpp`, 실행 중에 코드 패턴으로 찾습니다). 바이트를 찾지 못하면 로그에 남습니다.
