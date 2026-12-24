# exit-game

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · **한국어** · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

일시정지 메뉴에 "Mods"와 "게임 종료" 두 줄을(이 순서로) 추가하고, 닫기 전에 게임의 저장/불러오기 질문과 같은 형식의 확인 질문을 띄웁니다(화면 아래의 어두운 패널에 제목, 분홍색 선, 한 줄의 글, 예와 아니요 안내). 모든 내용은 게임 언어로 표시됩니다.

- 두 줄은 게임의 일시정지 목록에 속한 줄입니다. 게임이 자체 코드로 만들기 때문에 게임패드, 키보드, 마우스로 다른 줄처럼 움직이고 강조되며 미끄러져 들어옵니다. 다른 모드가 설정 옆에 넣는 줄 다음, 목록 맨 끝에 놓입니다. 게임 종료를 확인하거나 클릭하면 질문이 열리고, Mods를 선택하면 Mods 페이지(`features/mods-menu`)가 열려 닫힐 때까지 화면과 입력을 가져갑니다.
- 각 줄은 게임이 목록 설명을 읽는 동안 설정 줄을 복사해 만듭니다(`shared/pausehook.cpp`). 게임은 줄의 포커스를 이름으로 찾기 때문에 복사본에는 목록의 다른 줄에 없는 이름을 주고, 게임이 텍스트 테이블에서 찾는 해시를 고유 라벨로 줍니다. 그 조회에 건 훅이 이 해시에 게임 언어의 글을 돌려주며(`shared/texthook.cpp`), 종료와 게임 아이콘은 게임의 것입니다. 줄은 목록에서의 위치가 아니라 이 라벨로 구분하므로, 다른 모드가 어디에 줄을 추가해도 정확합니다. 게임의 명령 분배기에 건 훅이 이 줄에서 누른 확인을 알아채고 게임에 전달되지 않게 합니다. [PAUSE-MENU-ROWS.md](../../../../docs/translations/ko-KR/PAUSE-MENU-ROWS.md)는 다른 모드를 위해 이 방법을 설명합니다.
- 게임 버전이 주소를 가져온 버전이 아니거나 훅이 실패하면 게임은 아무것도 바꾸지 않고, 예전처럼 투명한 창이 두 줄을 게임 위에 그립니다(`overlay.cpp`). 우리 줄이 선택된 동안에는 게임의 줄을 선택되지 않은 상태로 그립니다(`shared/pausemenu.cpp`). 어느 방식을 쓰는지는 로그에 남습니다(`exit-game: the pause rows are ...`).
- 예: 게임패드의 X / Xbox A, Enter 또는 안내 클릭. 게임 창에 `WM_CLOSE`를 보내고, 10초 뒤에도 프로세스가 살아 있으면 종료시킵니다.
- 아니요: 게임패드의 O / Xbox B, Esc 또는 Backspace, 또는 안내 클릭.
- 안내에는 마지막으로 사용한 장치에 따라 키, PlayStation 도형 또는 Xbox 글자가 표시됩니다(`shared/devices.cpp`). 게임패드를 쓰는 중에는 질문 위에 포인터가 보이지 않습니다.
- 언어는 `shared/gamelang.cpp`에서 가져오며, 메뉴를 열 때마다 한 번 게임의 일시정지 메뉴 글을 읽습니다. 아무것도 찾지 못하면 시스템 언어를 씁니다.
- 어떤 줄이 선택되었는지는 게임 메모리에서 읽으므로(`pausemenu::selectedRow()`) 무엇이 선택을 옮겼든 정확하고, 줄의 라벨로 이 두 줄인지 알 수 있습니다.
- 훅은 다른 모드가 같은 함수에 이미 건 훅 뒤에 이어 붙고, 여러 모드가 같은 순간에 훅을 걸어도 깨지지 않습니다(`shared/hook.cpp`).

질문이 떠 있는 동안 게임은 게임패드와 키보드 입력을 받지 않으므로(`shared/inputblock.cpp`), 답할 때 일시정지 메뉴의 뒤로나 확인까지 눌리지 않습니다. 답하는 동안 누르고 있던 버튼은 뗄 때까지 가려집니다.

패치의 루프가 0.25초 멈추면 가려 둔 입력은 자동으로 게임에 돌아가고(`inputblock::heartbeat()`), 100ms를 넘긴 틱은 로그에 남습니다.

한계: 이 런처에서 입력 테이블을 찾지 못하면 로그에 남고, 게임도 답 입력을 받게 됩니다. 가리기는 버튼이 게임에 닿는 모든 경로에서 작동합니다. 런처의 패드 테이블, SDL, XInput(Steam 가상 패드 포함), 키보드 테이블, 창 메시지와 raw input, 키 폴링이며 `shared/inputblock.cpp`에 설명되어 있습니다.

파일: `exit_game.cpp`(동작), `overlay.cpp`(대체 방식의 그리기), `strings.cpp`(글. 게임에서 확인한 포르투갈어와 영어 항목 이름을 제외하면 번역은 게임이 아니라 이 프로젝트의 것입니다).
