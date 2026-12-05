# 📐 숫자 탐험대 (Number Explorers v2.3) 시스템 아키텍처 및 설계 명세

> 본 문서는 C11(`-std=c11`) 및 SDL2(`SDL2`, `SDL2_image`, `SDL2_ttf`, `SDL2_mixer`) 기반의 모듈화 구조(`NumberExplorers_2.3/include/`, `NumberExplorers_2.3/src/`)를 설계 수준에서 정리한 아키텍처 명세입니다.

---

## 1. 설계 다이어그램 및 명세 문서

현재 `docs/` 디렉터리에 수록된 최신 설계 산출물(`v2.3` 기준)은 다음과 같습니다.

- **비즈니스 목표 (임팩트 매핑)**: [IMPACT_MAPPING.png](./IMPACT_MAPPING.png)
- **프로젝트 작업 분할 구조 (WBS)**: [WBS_DIAGRAM.png](./WBS_DIAGRAM.png)
- **유스케이스 다이어그램 (`UC-01` ~ `UC-04`)**: [USECASE_DIAGRAM.png](./USECASE_DIAGRAM.png)
- **유스케이스 상세 명세서**: [USECASE.md](./USECASE.md)
- **시퀀스 다이어그램 (`UC-01` ~ `UC-04`)**:
  - [UC-01. 게임 한 판 하기](./SEQUENCE_DIAGRAM_UC01.png)
  - [UC-02. 수와 연산 연습하기](./SEQUENCE_DIAGRAM_UC02.png)
  - [UC-03. 오답 확인하기](./SEQUENCE_DIAGRAM_UC03.png)
  - [UC-04. 캐릭터와 배경 바꾸기](./SEQUENCE_DIAGRAM_UC04.png)
- **클래스 다이어그램**: [CLASS_DIAGRAM.png](./CLASS_DIAGRAM.png)

---

## 2. 계층별 모듈화 아키텍처 (`v2.3`)

유지보수성과 테스트 용이성(Linux 헤드리스 SDL 환경 자동화 검증)을 확보하기 위해 **핵심 규칙 로직**과 **UI 렌더링·입력 계층**의 책임을 분리했습니다.

| 계층 (Layer) | 주요 책임 | 대표 모듈 (`include/` · `src/`) |
| :--- | :--- | :--- |
| **메인·화면 제어 계층** | 애플리케이션 상태 전이, 메인 루프, 키보드·마우스 입력 처리 | `app.h`, `app.c`, `app_loop.c`, `app_input.c`, `app_match.c` |
| **핵심 규칙·학습 로직 계층** | UI와 독립된 369·구구단·숫자 기차·사칙연산 문제 생성 및 정답 판정 | `game.h`, `game.c`, `train.h`, `train.c`, `learn.h`, `learn.c`, `number_range.h` |
| **UI·시청각 연출 계층** | 화면 요소 배치(겹침 방지), `[F1]` 도움말, 캐릭터·배경·효과음·다국어 출력 | `scene_internal.h`, `scene_help.c`, `learn_ui.c`, `background.c`, `audio.c`, `i18n.c` |
| **데이터 영속성·복습 계층** | 코인·해금 판수 보상 계산, 오답 기록·숨김 처리, 로컬 세이브(`V9→V10`) 저장·복원 | `rewards.h`, `mistakes.h`, `review.c`, `save.c` |

---

## 3. 클래스 다이어그램 및 구현 모듈·유스케이스 매핑 목록

[CLASS_DIAGRAM.png](./CLASS_DIAGRAM.png)에 정의된 설계 클래스와 시퀀스 다이어그램 참여자(`scenes/app`, `game/train/learn`, `save/mistakes`, `review_logic`, `scene_inventory`), 그리고 실제 `include/`·`src/` 구현 파일의 매핑은 다음과 같습니다.

| 설계 클래스명 (`CLASS_DIAGRAM`) | 주요 역할 및 책임 | 대응 시퀀스 참여자 / 소스·헤더 파일 | 연결 유스케이스 |
| :--- | :--- | :--- | :--- |
| **`게임 시스템`** | 현재 모드(`enum`) 상태를 관리하고, 정답 확인(`정답확인()`), 클리어 여부 판정(`클리어여부확인()`), 클리어 코인 지급(`클리어코인지급()`) 등 전체 흐름을 총괄합니다. | `메인·화면 제어 (scenes / app)`<br>`app.h`, `app.c`, `app_loop.c`, `app_match.c`, `app_input.c` | 전체 흐름 제어 (`UC-01` ~ `UC-04`) |
| **`플레이어`** | 게임 클리어 횟수(`int`)와 보유 코인(`int`)을 관리하며, 코인 획득(`코인획득()`) 및 차감(`코인차감()`) 상태를 유지합니다. | `저장·보유 데이터 (save / progress)`<br>`app.h`, `save.c`, `rewards.h` | `UC-01`, `UC-04` |
| **`코인`** | 보유 코인, 아이템 및 배경 비용, 클리어 코인 기준을 정의하고 보상·결제 산출을 담당합니다. | `저장·보유 데이터 (save / progress)`<br>`rewards.h`, `save.c` | `UC-01`, `UC-04` (`UC-04.2`) |
| **`인벤토리(상점)`** | 보유 캐릭터·배경 여부(`bool`)와 해금 금액(`int`)을 확인해 코인 구매 및 클리어 판수 기반 해금·장착을 처리합니다. | `인벤토리(상점) 모듈 (scene_inventory)`<br>`scene_internal.h`, `rewards.h`, `save.c` | `UC-04` (`UC-04.1` ~ `UC-04.3`) |
| **`학습`** | 숫자 학습(`learn`), 구구단표(`enum`), 사칙연산 연습 게임(`enum`)의 상위 학습 흐름과 `[F1]` 단계별 도움말 연동을 제어합니다. | `게임·연습 모듈 (learn / study)`<br>`learn.h`, `learn.c`, `learn_ui.c`, `scene_help.c` | `UC-02` |
| **`사칙연산`** | 계산 종류(`enum`), 숫자 범위(`10/50/100 이하`), 정답·진행 횟수를 관리하며 그림 힌트 기반 사칙연산 4종 연습을 수행합니다. | `게임·연습 모듈 (learn / study)`<br>`learn.h`, `learn.c`, `learn_ui.c`, `number_range.h` | `UC-02` (`UC-02.2`) |
| **`숫자 학습`** | `0 ~ 10,000` 범위의 이전 수·다음 수 탐색, 바로가기(`1 / 100 / 1,000 / 9,990`), 자동 넘김 및 한글 수 읽기를 처리합니다. | `게임·연습 모듈 (learn / study)`<br>`learn.h`, `learn.c`, `learn_ui.c`, `i18n.c` | `UC-02` (`UC-02.1`) |
| **`369`** | 게임 규칙(기본·아이템전·AI 대전·큰 수 연습), 난이도, 하트 수, 박수 횟수, 돌발 이벤트, 타이머, 현재 진행 숫자를 관리합니다. | `게임·연습 모듈 (game)`<br>`game.h`, `game.c`, `app_match.c` | `UC-01` (`UC-01.1`) |
| **`구구단`** | 출제 단(`2~9단`·랜덤), 구구단표(`enum`), 문제 생성(`문제 생성()`), 보기 3개 선택지 생성(`선택지 생성: int[3]`), 진행 횟수를 관리합니다. | `게임·연습 모듈 (game)`<br>`game.h`, `game.c`, `learn_ui.c` | `UC-01` (`UC-01.2`) |
| **`숫자 기차`** | `0 ~ 100` 수열 규칙 확인(`수열 규칙 확인`) 및 10개 역 진행 횟수(`진행 횟수`)를 관리하며 빈칸 추론 문제를 출제·판정합니다. | `게임·연습 모듈 (train)`<br>`train.h`, `train.c`, `train_rule.h` | `UC-01` (`UC-01.3`) |
| **`아이템`** | 369 아이템전에서 사용하는 보호막(`bool`), `+2초` 시간 연장(`float`), 건너뛰기(`bool`), 보유 수량 및 사용 여부를 관리합니다. | `게임·연습 모듈 (game)`<br>`game.h`, `game.c` | `UC-01` (`UC-01.1`) |
| **`게임 설정`** | 369·구구단·숫자 기차별 모드 설정과 정답 확인, 클리어 코인 및 클리어 여부 조건을 제어합니다. | `게임·연습 모듈 (game / train)`<br>`game.h`, `train.h`, `rewards.h` | `UC-01` |
| **`오답 데이터`** | 369 오답, 구구단 오답, 숫자 기차(및 사칙연산 학습) 오답 발생 내역을 수집·기록합니다. | `저장·오답 데이터 (save / mistakes)`<br>`mistakes.h`, `save.c` | `UC-01`, `UC-02`, `UC-03` |
| **`오답노트`** | 기록된 오답의 정답 확인, 문제별 오답 횟수, 입력한 오답을 모드별 탭으로 조회하고 이해한 문제 숨김(`이해했어요`)을 처리합니다. | `오답노트 모듈 (review_logic)`<br>`mistakes.h`, `review.c`, `save.c` | `UC-03` (`UC-03.1` ~ `UC-03.2`) |
| **`설정`** | 배경음악, 효과음, 전체화면, 캐릭터 움직임(켜짐/줄이기), 한국어·영어 이중 언어 설정 및 초기 상태값을 제어·저장합니다. | `메인·화면 제어 / 저장 데이터 (app / save)`<br>`i18n.h`, `i18n.c`, `audio.c`, `background.c`, `save.c` | 전체 환경 제어 |
