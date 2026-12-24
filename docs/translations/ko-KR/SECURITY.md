# 보안

[English](../../../SECURITY.md) · [Português (Brasil)](../pt-BR/SECURITY.md) · [Português (Portugal)](../pt-PT/SECURITY.md) · [Español (España)](../es-ES/SECURITY.md) · [Español (México)](../es-MX/SECURITY.md) · [Français](../fr-FR/SECURITY.md) · [Deutsch](../de-DE/SECURITY.md) · [Italiano](../it-IT/SECURITY.md) · [Polski](../pl-PL/SECURITY.md) · [Русский](../ru-RU/SECURITY.md) · **한국어** · [简体中文](../zh-CN/SECURITY.md) · [繁體中文](../zh-TW/SECURITY.md)

Vice Patch는 게임 프로세스 안에서 실행되는 DLL이므로 결함이 중요할 수 있습니다. 비공개로 알려 주세요.

## 신고

이 저장소의 GitHub 페이지에서 **Security > Report a vulnerability**를 사용하세요. 이 문제로 공개 이슈를 열지 마세요. 무엇을 발견했는지, 재현 방법, 사용한 버전을 적어 주세요.

관리자가 가능한 한 빨리 답하고 무엇을 계획하는지 알려 드립니다. 작은 프로젝트라 정해진 응답 시간은 없습니다.

## 범위

- 이 저장소의 코드(`src/`와 빌드 스크립트).
- DLL이 게임 프로세스에 하는 일: 읽고 쓰는 메모리, 주입하는 입력, 그리는 창.

## 사용자로서 안전하게 지내기

- 이 저장소의 릴리스에서만 내려받거나 직접 빌드하세요.
- 신뢰하는 다른 모드만 설치하세요. 이 모드처럼 게임 안에서 실행됩니다.
- 패치는 오프라인 플레이 전용입니다.
