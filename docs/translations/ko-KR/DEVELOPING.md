# 개발

[English](../../DEVELOPING.md) · [Português (Brasil)](../pt-BR/DEVELOPING.md) · [Português (Portugal)](../pt-PT/DEVELOPING.md) · [Español (España)](../es-ES/DEVELOPING.md) · [Español (México)](../es-MX/DEVELOPING.md) · [Français](../fr-FR/DEVELOPING.md) · [Deutsch](../de-DE/DEVELOPING.md) · [Italiano](../it-IT/DEVELOPING.md) · [Polski](../pl-PL/DEVELOPING.md) · [Русский](../ru-RU/DEVELOPING.md) · **한국어** · [简体中文](../zh-CN/DEVELOPING.md) · [繁體中文](../zh-TW/DEVELOPING.md)

## 구성

```
src
├── main.cpp          DLL의 진입점과 루프. 어떤 기능도 알지 못함
├── features.cpp      기능 목록, 한 줄에 하나
├── features.h
├── shared            둘 이상의 기능이 쓰는 코드
│   ├── devices.cpp
│   ├── diagnostic.cpp
│   ├── extenderrows.cpp
│   ├── feature.h
│   ├── game.cpp
│   ├── gamelang.cpp
│   ├── gamestart.cpp
│   ├── hook.cpp
│   ├── inifile.cpp
│   ├── input.cpp
│   ├── inputblock.cpp
│   ├── lastinput.cpp
│   ├── layered.h
│   ├── log.cpp
│   ├── pad.cpp
│   ├── palms.cpp
│   ├── palms_data.cpp
│   ├── pausehook.cpp
│   ├── pausemenu.cpp
│   ├── question.cpp
│   ├── settings.cpp
│   ├── texthook.cpp
│   ├── ui.cpp
│   ├── window.cpp
│   └── update        업데이터: 확인, 다운로드, 파일 교체(그리기 없음)
└── features          수정마다 폴더 하나, 각각 자체 README.md
    ├── exit-game
    ├── filters
    ├── mods-menu
    ├── pad-cursor
    ├── skip-start
    └── update
tests                 test.bat이 실행하는 검사
scripts               릴리스에 서명하는 sign-update.ps1
```

`main.cpp`는 스레드를 시작해 모든 기능의 `init`을 한 번 호출한 뒤 루프에서 `tick`을 호출합니다. `Feature`는 이름, `init`, `tick`, 그리고 선택적으로 `start`, `busy`, `first` 플래그로 이루어집니다(`src/shared/feature.h` 참고). 게임 시작에는 두 단계가 있습니다. `first`로 표시한 기능은 게임이 시작되면(`gamestart.cpp`) 시작하고, 나머지는 그중 어느 것도 `busy`가 아니게 된 뒤에 시작합니다. 지금 첫 단계는 업데이터와 pad cursor입니다(업데이터 페이지 위에서는 포인터가 계속 숨어 있어야 합니다). 게임이 시작되자마자 입력을 찾아 게임에서 가리므로, 첫 단계의 페이지는 게임이 반응하지 않게 막을 수 있습니다.

수정 사항을 추가하려면 `src/features/<name>/`를 만들고 `Feature`를 작성해 `src/features.cpp`에 추가하세요. `build.bat`은 폴더마다 따로 컴파일하므로 기능 사이에 파일 이름이 겹쳐도 됩니다. "폴더마다 따로"의 유일한 예외는 `src/shared/update/`이며, `build.bat`이 별도의 줄에 적습니다.

## 공유 코드

| 파일 | 제공하는 것 |
|---|---|
| `game.cpp` | 메모리에서 읽은 게임 상태 |
| `window.cpp` | 게임 창 찾기와 맨 앞에 있는지 확인 |
| `devices.cpp` | 마지막 실제 입력의 장치를 모드가 직접 판별: 키보드와 마우스는 저수준 훅, 게임패드는 XInput과 Windows.Gaming.Input(PlayStation은 제조사로 Xbox와 구분) |
| `input.cpp` | 버튼 안내와 포인터를 위한 마지막 입력 장치(키보드/마우스인지 패드인지, 어떤 패드인지), `devices.cpp` 기반 |
| `pad.cpp` | 우리 화면이 반응하는 키를 위한 SDL3와 XInput의 패드 버튼 |
| `inputblock.cpp` | 모든 경로(런처의 테이블, SDL, XInput, 키보드 메시지와 폴링)에서 게임의 입력을 가리고, 게임이 읽는 값에 패드 버튼을 더함 |
| `pausehook.cpp` | 게임이 일시정지 목록을 만드는 동안 줄을 추가하고, 다른 모드의 줄과 구별하며, 그 줄의 확인 입력을 감지(방법은 [PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)) |
| `extenderrows.cpp` | 자체 줄이 있는 스크립트 확장기가 로드되어 있으면 일시정지 줄 두 개를 확장기에 요청 |
| `texthook.cpp` | 게임 라벨에 쓰는 자체 글 |
| `pausemenu.cpp` | 어떤 일시정지 줄이 선택되었는지, 그리고(대체 방식에서) 게임의 코드로 줄을 선택되지 않은 상태로 그리기 |
| `gamelang.cpp` | 게임에서 설정한 언어를 일시정지 메뉴 글에서 읽음 |
| `lastinput.cpp` | 마지막에 쓴 장치 종류를 나타내는 바이트. 쓰기만 하며, 게임의 버튼 안내가 `devices.cpp`가 찾은 장치를 따르게 함 |
| `gamestart.cpp` | 게임이 시작된 시점(게임 메모리에서 읽은 시작 화면의 HUD 요소가 보임)을 알아 시작 단계를 개시하고, 시작 화면이 떠 있는지 확인 |
| `settings.cpp` | mods 폴더의 `hexabyss-update.ini`에 있는 플레이어의 선택: 언어, 별 제안, 모드별 숫자 |
| `inifile.cpp` | 그 파일의 섹션을 설정 묶음마다 위에 제목과 설명, 값마다 뒤에 설명이 오도록 배치해 직접 고칠 수 있게 함(`setValue`는 값이 바뀌어도 설명을 유지). `src/settings_layout.cpp`는 Vice Patch 섹션의 묶음을 나열하고(새 설정을 두는 기능은 자기 묶음을 추가), `main.cpp`가 시작할 때 한 번 실행 |
| `ui.cpp` | 게임의 제목 글꼴, 하단 바의 안내, 그에 답하는 키와 버튼 |
| `question.cpp` | 게임 스타일의 질문 패널과 답. 게임 종료와 업데이터가 사용 |
| `layered.h` | 게임의 1080p 배치 위에 투명한 창을 놓고 그리기 |
| `palms.cpp`, `palms_data.cpp` | 두 개의 마스크로 만든 전체 화면 페이지의 야자수 실루엣 |
| `update/` | 새 릴리스 찾기, 파일 검증과 교체, 한 프로세스의 모드들이 확인을 나누는 방식([UPDATING.md](UPDATING.md) 참고) |
| `hook.cpp`, `log.cpp` | 훅(여러 모드가 동시에 설치할 때 다른 모드가 이미 건 함수에도)과 로그 |

## 빌드와 시험

`build.bat`은 `build\dist\VicePatch.dll`을 만듭니다. 게임을 닫고 DLL을 `mods` 폴더에 복사한 뒤 게임을 시작하세요. 로그는 DLL 옆의 `VicePatch.log`이고, 그전 실행의 로그는 `VicePatch.previous.log`입니다.

`test.bat`은 게임이 필요 없는 검사를 빌드하고 실행합니다.

## 주의할 점

- `windows.h`는 `near`와 `small`을 정의합니다. 이름으로 쓰지 마세요.
- `NOMINMAX`를 정의하고 GDI+와 함께 `std::min`, `std::max`를 쓰세요.
- `__try`는 되감기가 필요한 C++ 객체가 없는 작은 함수에서만 동작합니다.
- 게임의 메모리 배치는 한 빌드에서 가져온 것입니다. 테이블을 찾지 못하면 기능은 로그에 남기고 아무것도 하지 않습니다.
- 다른 모드도 같은 함수에 훅을 걸며, 같은 순간일 때가 많습니다. 처음 바이트를 한 번 읽고 그대로일 때만 쓰는 `hook::installOrChain`을 사용하고, 훅이 실행되는 순서에 기대지 마세요.
- 일시정지 목록에 추가한 줄은 목록의 위치가 아니라 라벨로 찾습니다. 다른 모드도 앞뒤에 줄을 추가합니다.
