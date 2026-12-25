# 기능

[English](../../FEATURES.md) · [Português (Brasil)](../pt-BR/FEATURES.md) · [Português (Portugal)](../pt-PT/FEATURES.md) · [Español (España)](../es-ES/FEATURES.md) · [Español (México)](../es-MX/FEATURES.md) · [Français](../fr-FR/FEATURES.md) · [Deutsch](../de-DE/FEATURES.md) · [Italiano](../it-IT/FEATURES.md) · [Polski](../pl-PL/FEATURES.md) · [Русский](../ru-RU/FEATURES.md) · **한국어** · [简体中文](../zh-CN/FEATURES.md) · [繁體中文](../zh-TW/FEATURES.md)

Vice Patch가 하는 모든 일을 기능마다 한 절씩 설명합니다. 각 기능은 `src/features/`의 폴더에도 동작을 자세히 적은 README가 있습니다.

| 기능 | 하는 일 |
|---|---|
| [게임 종료](#게임-종료) | 일시정지 메뉴 끝의 "게임 종료" 줄 |
| [Mods 페이지](#mods-페이지) | 종료 위의 "Mods" 줄과 각 모드의 설정 페이지 |
| [화면 필터](#화면-필터) | 게임의 비네트, 색조, 그레인, 렌즈 효과, 아지랑이를 제거 |
| [시작 건너뛰기](#시작-건너뛰기) | 어두운 타이틀 화면을 알아서 넘김 |
| [게임패드 포인터](#게임패드-포인터) | 게임패드를 쓰는 동안 마우스 포인터를 숨김 |

게임 언어는 게임 자체의 일시정지 메뉴 글에서 읽으므로, 게임 종료 줄과 확인 질문은 게임에서 설정한 언어를 따릅니다.

## 게임 종료

일시정지 메뉴에는 게임을 끝낼 방법이 없습니다. 이 기능은 목록 끝, Mods 다음에 줄을 추가합니다.

- Mods에서 아래로 내려가거나 지도에서 위로 올라가 선택합니다. 방향 패드, 스틱, 화살표 키를 씁니다. 클릭해도 됩니다.
- 게임 자체의 강조 표시는 있던 줄에서 빠지므로 한 줄만 선택된 것처럼 보입니다.
- 확인하면 게임의 저장/불러오기 질문과 같은 형식의 질문이 열립니다. 예를 고르면 닫기 버튼처럼 게임 창을 닫고, 아니요는 메뉴로 돌아갑니다.
- 안내에는 마지막으로 사용한 장치에 따라 Xbox 글자, PlayStation 도형 또는 키가 표시됩니다.
- 질문이 떠 있는 동안 게임은 입력을 받지 않으므로, 답할 때 메뉴의 버튼까지 눌리지 않습니다.

자세한 내용: [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.ko-KR.md).

## 시작 건너뛰기

게임은 어두운 화면으로 열리고 버튼을 기다립니다. 패치는 게임 메모리를 통해 이 시작 화면이 떠 있음을 알고 대신 버튼을 누릅니다. 게임패드를 먼저 쓰고, 대안으로 Shift를 씁니다. 그 뒤 게임은 사용 중인 장치(PlayStation 또는 Xbox 패드)의 버튼 안내를 보여 줍니다.

자세한 내용: [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.ko-KR.md).

## 게임패드 포인터

게임패드로 플레이하는 동안에도 마우스 포인터가 화면에 남습니다. 게임패드의 첫 입력에 숨기고, 키보드나 마우스의 첫 입력에 다시 나타납니다. 타이틀 화면에서는 어떤 장치를 쓰든 숨겨집니다.

자세한 내용: [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.ko-KR.md).

## Mods 페이지

일시정지 메뉴 끝에서 "게임 종료" 위에 "Mods" 줄이 있습니다. 확인(또는 클릭)하면 게임의 설정 페이지처럼 만든 페이지가 열립니다. 위의 탭이 모드이고, 왼쪽 줄이 선택한 모드의 설정이며, 오른쪽에 선택한 줄의 설명이 있습니다.

- 위아래로 줄을 옮기고, 좌우로 값을 바꾸며(누르고 있으면 반복), 범퍼 버튼 또는 Q와 E로 모드를 바꿉니다. X 버튼이나 키는 줄을 기본값으로 되돌리고, 뒤로는 페이지를 닫습니다.
- 모든 것을 클릭할 수도 있습니다. 페이지에는 게임 스타일의 슬라이더, 스위치, 선택 항목, 라디오 버튼이 있습니다.
- Vice Patch 탭에는 화면 필터가 있고 그 아래에 "시작할 때 확인"(업데이트)이 있습니다. 선택은 `hexabyss-update.ini`에 저장되며, 직접 고치고 싶다면 각 항목이 주석으로 설명되어 있습니다.
- 페이지는 게임 언어로 표시되고 열려 있는 동안 일시정지 메뉴를 덮습니다. 그동안 게임은 입력을 받지 않습니다.

자세한 내용: [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.ko-KR.md).

## 화면 필터

게임은 화면 가장자리와 위쪽에 어두운 비네트를, 화면 전체에 따뜻한 황록색 색조를 입히며, 일부 효과에서는 필름 그레인, 렌즈 색 번짐과 왜곡, 뜨거운 지면 위의 아지랑이를 더합니다. 각 항목은 Mods 페이지의 Vice Patch 탭에 슬라이더가 있습니다. 0은 제거하고 10은 게임 그대로(기본값) 둡니다. 선택은 기억됩니다.

자세한 내용: [src/features/filters/README.md](../../../src/features/filters/docs/README.ko-KR.md).
