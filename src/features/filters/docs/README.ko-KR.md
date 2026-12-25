# filters

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · **한국어** · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

게임의 화면 필터를 없앱니다. 어두운 비네트, 황록색 색조, 필름 그레인, 렌즈 효과(색 번짐과 왜곡), 아지랑이입니다. 각 필터는 게임 원래 필터의 일부를 남기며, 0(끔)부터 100(게임 그대로, 기본값)까지 정합니다.

- 게임의 timecycle은 프레임마다 float 배열 하나를 주고 그 위에 수정값을 적용합니다. 이 갱신에 건 훅은 게임의 코드를 실행한 뒤, 필터의 각 값을 중립값으로, 또는 중립값에 게임이 준 값의 남길 비율을 더한 값으로 유지합니다(`filters.cpp`). 그래서 약하게만 한 필터는 여전히 날씨를 따라갑니다.
- 값은 게임의 이름 테이블에서 이름의 joaat 해시로 찾습니다(필터 5개, 값 26개). 각 필터의 값은 `kVars`에 있습니다.
- 주소는 지원하는 버전의 것입니다. 훅을 걸기 전에 함수의 첫 바이트를 확인하며, 이름 테이블이 비어 있는 동안에는 훅을 설치하지 않습니다. 일치하지 않으면 필터는 아무것도 하지 않습니다. 다른 모드가 이미 훅을 건 함수도 해당합니다. 필터의 훅은 그 앞에 걸리며 둘 다 실행됩니다.
- 선택은 `hexabyss-update.ini`의 `[Vice Patch]` 섹션에 보관됩니다. `vignette`, `colourFilter`, `filmGrain`, `lensEffects`, `heatHaze`이며 각각 0부터 100까지의 숫자입니다. 값 뒤에 설명이 붙어 있어 파일을 직접 고칠 수 있습니다. 숫자를 바꾸고 게임을 다시 시작하거나 Mods 페이지의 슬라이더를 쓰세요.
