# Vice Patch

DLL 하나에 담은 수정 사항과 작은 추가 기능입니다. 비공식 패치라고 생각하면 됩니다. 수정 사항마다 폴더가 따로 있어 하나씩 읽을 수 있습니다.

![Vice Patch](../../../art/vice-patch-banner.png)

[English](../../../README.md) · [Português (Brasil)](../pt-BR/README.md) · [Português (Portugal)](../pt-PT/README.md) · [Español (España)](../es-ES/README.md) · [Español (México)](../es-MX/README.md) · [Français](../fr-FR/README.md) · [Deutsch](../de-DE/README.md) · [Italiano](../it-IT/README.md) · [Polski](../pl-PL/README.md) · [Русский](../ru-RU/README.md) · **한국어** · [简体中文](../zh-CN/README.md) · [繁體中文](../zh-TW/README.md)

## 설치

1. [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip)을 내려받습니다.
2. `mods` 폴더에 압축을 풉니다(런처에서: **Mods > Open folder**). zip 파일 최상위에 `VicePatch.dll`과 라이선스가 있으니 `mods`에 바로 풀면 됩니다.
3. 게임을 시작합니다.

설치 프로그램도, 명령 프롬프트도, 추가 폴더도 필요 없습니다. 제거하려면 `VicePatch.dll`을 삭제하세요.

이후 버전은 스스로 업데이트할 수 있습니다. DLL은 게임을 시작할 때 새 버전을 확인하고, 게임이 로드되면 무엇이든 설치하기 전에 먼저 묻는 전체 화면 페이지를 보여 줍니다. 끄려면 일시정지 메뉴의 Mods 페이지에서 업데이트 항목의 "시작할 때 확인"을 끄세요. 그 뒤로는 어떤 요청도 보내지 않습니다. 자세한 내용은 [docs/UPDATING.md](UPDATING.md)에 있습니다.

## 기능

- **게임 종료:** 일시정지 메뉴 맨 아래에 게임 언어로 된 "게임 종료" 줄이 생기고, 게임 자체의 화면이 열려 저장 후 종료, 취소, 저장하지 않고 종료(길게 누르기)를 고를 수 있습니다. 런처가 데이터 폴더를 알려 주면 "저장 후 종료"는 닫기 전에 그 폴더에 새 자동 저장이 생겼는지 확인합니다.
- **Mods 페이지:** "게임 종료" 위의 "Mods" 줄을 누르면 게임의 설정 화면이 Vice Patch 탭과 함께 열립니다. 이 탭에서 게임의 화면 필터를 끄고 업데이트 확인을 켜고 끌 수 있습니다.
- **화면 필터:** 어두운 비네트, 황록색 색조, 필름 그레인, 렌즈 효과, 아지랑이를 Mods 페이지에서 각각 줄이거나 끕니다.
- **시작 화면 건너뛰기:** 어두운 타이틀 화면을 알아서 넘깁니다. TrueKeys가 로드된 네이티브 런처에서는 키보드 대안이 Enter를 눌러 프로필을 수락합니다. 쓸 수 있는 게임패드가 있으면 여전히 게임패드가 우선입니다.
- **패드 커서:** 게임패드로 플레이하면 마우스 포인터가 더 이상 게임에 나타나지 않습니다. 키보드나 마우스를 처음 입력하면 다시 나타납니다.
- **진동:** 게임패드를 쓰면 모드 자체 화면이 이동과 선택마다 짧은 진동으로 응답합니다.
- **업데이트:** 새 버전이 나오면 게임 안의 전체 화면 페이지가 알려 주고, 동의하면 설치합니다. 언어를 따로 고를 수 있습니다.

각 기능은 [docs/FEATURES.md](FEATURES.md)에 설명되어 있습니다.

Vice Patch는 Mods와 게임 종료를 추가하기 전에 일시정지 메뉴에 설정 줄이 있는지 확인합니다. 그래서 Vice Patch가 직접 줄을 추가할 때 상점의 설명과 아이템 카운터가 여러 번 나타나지 않습니다.

Vice Patch는 키보드와 마우스는 물론 Xbox와 PlayStation(DualSense) 컨트롤러에서도 작동합니다. PlayStation 컨트롤러는 Steam 없이도 Mods 줄과 게임 종료 줄을 오갈 수 있습니다. Vice Patch가 게임이 읽는 입력에서 직접 읽어 오기 때문입니다. 게임으로 자체 Windows 프로그램을 만드는 런처에서도 마찬가지입니다. 이런 런처는 타이틀 화면을 스스로 넘기거나 자체 종료 줄을 추가할 수도 있습니다. Vice Patch는 로드될 때 둘 다 꺼서 각각 한 번만 이루어지게 합니다. 첫 번째를 끄면 런처의 더 빠른 첫 로딩도 함께 꺼집니다.

## 로그

DLL은 자기 옆에 `VicePatch.log`를 기록하고, 이전 실행의 로그는 `VicePatch.previous.log`로 남깁니다. 로그에는 찾은 버전과 언어, 일시정지 메뉴의 상태가 담기고, `diagnostic:`으로 시작하는 줄에는 Windows 버전, mods 폴더의 파일(이름과 크기), 게임 프로세스에 로드된 다른 모듈 수와 그중 게임을 후킹하는 것으로 알려진 종류의 수가 담깁니다. 폴더 이름, 프로그램 이름 같은 개인 정보는 기록하지 않으며 컴퓨터 밖으로 나가는 것은 없습니다. 버그를 알릴 때 로그를 첨부하고 함께 쓰는 다른 모드를 적어 주세요. 게임이 멈추거나 이상해 보이면 `mods` 폴더에 `VicePatch.dll`만 두고 한 번 실행해 보세요. 정상이라면 다른 모드를 하나씩 되돌려 함께 작동하지 않는 모드를 찾아 알려 주세요. 방법은 [SUPPORT.md](SUPPORT.md)에 있습니다.

## 빌드

"Desktop development with C++"가 포함된 Visual Studio 또는 Build Tools를 설치한 뒤 `build.bat`를 실행합니다. DLL은 `build\dist\VicePatch.dll`에 만들어집니다. 코드 설명은 [docs/DEVELOPING.md](DEVELOPING.md)에 있습니다.

일시정지 메뉴에 줄을 추가하려는 모드 제작자는 [docs/PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)를 따라 주세요. 그러면 서로 다른 모드의 줄이 함께 작동합니다.

## 기여하기

게임에서 잘못된 점을 발견했나요? 이슈를 열어 주세요. 고치는 방법을 아시나요? 풀 리퀘스트를 보내 주세요. 둘 다 환영하며, 방법은 [CONTRIBUTING.md](CONTRIBUTING.md)에 있습니다. [SUPPORT.md](SUPPORT.md)와 [SECURITY.md](SECURITY.md)도 참고하세요. 참여하는 모든 분은 [행동 강령](CODE_OF_CONDUCT.md)을 따릅니다.

## 라이선스

MIT. [LICENSE](../../../LICENSE)를 참고하세요.
