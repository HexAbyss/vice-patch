# 기여하기

[English](../../../CONTRIBUTING.md) · [Português (Brasil)](../pt-BR/CONTRIBUTING.md) · [Português (Portugal)](../pt-PT/CONTRIBUTING.md) · [Español (España)](../es-ES/CONTRIBUTING.md) · [Español (México)](../es-MX/CONTRIBUTING.md) · [Français](../fr-FR/CONTRIBUTING.md) · [Deutsch](../de-DE/CONTRIBUTING.md) · [Italiano](../it-IT/CONTRIBUTING.md) · [Polski](../pl-PL/CONTRIBUTING.md) · [Русский](../ru-RU/CONTRIBUTING.md) · **한국어** · [简体中文](../zh-CN/CONTRIBUTING.md) · [繁體中文](../zh-TW/CONTRIBUTING.md)

도와주셔서 감사합니다. Vice Patch는 게임의 수정 사항과 작은 추가 기능을 담은 DLL 하나입니다. 수정 사항마다 자체 폴더가 있으므로 기여는 보통 폴더 하나와 목록의 한 줄입니다.

## 게임에서 잘못된 점을 발견했나요?

코드를 쓰지 않아도 됩니다. 게임이 이상하게 동작하고 패치로 고칠 수 있을 것 같다면 "Fix or feature suggestion" 양식으로 [이슈를 열어](https://github.com/HexAbyss/vice-patch/issues/new/choose) 주세요. 게임의 어느 부분에서 일어나는지, 무엇이 보이는지, 무엇을 기대했는지 적어 주세요. 영상이나 스크린샷이 도움이 되며, 패치와 관련이 있다면 `VicePatch.log`도 좋습니다.

## 수정 방법이 있나요?

풀 리퀘스트를 보내 주세요. 새 수정 사항은 `src/features/<name>/` 아래의 `README.md`가 있는 폴더 하나와 `src/features.cpp`의 한 줄입니다. 코드 구성은 [docs/DEVELOPING.md](DEVELOPING.md)에 있고 나머지는 아래 단계가 설명합니다. 아이디어가 맞는지 확실하지 않으면 먼저 이슈를 열어 물어보세요.

## 변경 사항이 들어갈 곳

- **게임의 수정이나 작은 추가 기능:** 여기의 `src/features/` 아래 기능 폴더입니다.
- **종료 줄의 번역:** 여기의 `src/features/exit-game/strings.cpp`입니다. 게임 자체의 글과 대조한 것은 포르투갈어(브라질)와 영어뿐이므로, 그 언어로 게임을 하는 원어민의 교정을 환영합니다.

## 시작하기 전에

1. [열린 이슈](https://github.com/HexAbyss/vice-patch/issues)를 확인하세요. 아이디어가 없으면 이슈를 열고 무엇을 할지 적어 주세요.
2. `feat/...` 또는 `fix/...` 이름의 브랜치에서 작업하세요. `main`에 커밋하지 마세요.
3. 풀 리퀘스트는 작게, 한 가지 주제로 유지하세요.

## 모든 변경이 지켜야 할 것

- 오프라인 전용입니다. 여기의 어떤 것도 온라인 플레이에 손대면 안 됩니다.
- DLL 하나, 설치 프로그램 없음, 사용자를 위한 추가 파일 없음. 설치는 계속 "파일 하나를 `mods`에 복사"입니다.
- 저장소에 게임 파일, 키, 추출한 에셋을 넣지 않습니다. 패치가 동작하는 스크린샷은 괜찮습니다.
- 기능마다 `README.md`가 있는 자체 폴더가 있습니다. 두 번째 기능이 필요로 하는 코드는 `src/shared/`로 옮기고, 그전까지는 기능 안에 둡니다.
- 코드, 문서, 커밋 메시지는 영어로 작성하세요.

## 빌드

Visual Studio 또는 "Desktop development with C++"가 포함된 Build Tools가 필요합니다. 저장소 폴더에서:

```
build.bat
```

`build\dist\VicePatch.dll`이 만들어집니다. 게임을 닫은 상태에서 `mods` 폴더에 복사하고 게임에서 변경 사항을 확인하세요. 코드 구성은 [docs/DEVELOPING.md](DEVELOPING.md)에 설명되어 있습니다.

## 풀 리퀘스트 열기

- 무엇을 왜 바꿨는지, 어떻게 시험했는지 적어 주세요. 게임에서 실행하지 않았다면 그렇게 적으세요.
- `Closes #N`으로 닫을 이슈를 연결하세요.
- 풀 리퀘스트 양식을 작성하세요.

관리자가 검토하고 병합합니다. 자신의 풀 리퀘스트를 직접 병합하지 마세요.

## 시험

좋은 시험 보고는 패치만큼 쓸모가 있습니다. 사용한 게임 빌드와 런처 버전, 무엇을 했고 무엇을 보았는지 적고 `VicePatch.log`를 첨부하세요(문제의 실행이 그전 것이었다면 `VicePatch.previous.log`도).

기여하면 작업물이 [MIT 라이선스](../../../LICENSE)로 공개되는 데 동의하고 [행동 강령](CODE_OF_CONDUCT.md)을 따르는 것으로 간주합니다.
