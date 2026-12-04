## 개요

**Lambda Expression**, **STL Algorithm + Lambda**, 그리고 **Factory Method Pattern** 을 실습합니다.
총 3문제로 구성되어 있으며, 각 `problem*.cpp` 파일의 TODO 를 구현하세요.
`main.cpp` 와 각 파일의 `runner` / `제공` 영역은 수정하지 않습니다.

- **Problem 1 ~ 2**: `main.cpp` + `problem{n}.cpp` 를 문제별로 따로 컴파일하여 자동 채점됩니다.
  (한 문제가 컴파일되지 않아도 나머지 문제는 채점됩니다.)
- **Problem 3**: `problem3.cpp` 를 단독으로 컴파일하며, 고정 출력과 비교하여 채점됩니다.
- Problem 1, 3 은 TODO 를 구현하기 전에는 컴파일되지 않습니다.
  Problem 2 는 함수 본문이 비어 있어도 컴파일되므로, 하나씩 구현하며 결과를 확인할 수 있습니다.

| 문제 | 주제 | 배점 |
|---|---|---|
| Problem 1 | Lambda Expression | 33 |
| Problem 2 | STL Containers, Algorithm 과 Lambda Expression | 33 |
| Problem 3 | Factory Method Pattern | 34 |

---

## 개발 환경 준비

g++ 컴파일러가 필요합니다. 이미 설치되어 있다면 다음 단계로 넘어가세요.

| 운영체제 | 설치 방법 |
|---|---|
| Windows | [MSYS2](https://www.msys2.org/) 설치 후 `pacman -S mingw-w64-ucrt-x86_64-gcc` |
| macOS | 터미널에서 `xcode-select --install` |
| Linux (Ubuntu) | `sudo apt install build-essential` |

설치 확인:
```bash
g++ --version
```

---

## 파일 구조

```
homework13/
├── main.cpp              ← 수정 금지. Problem 1~2 테스트 실행 로직 (-DPROBLEM=n 으로 문제 선택).
├── problem1.cpp          ← Problem 1 구현 (Lambda Expression)
├── problem2.cpp          ← Problem 2 구현 (STL Containers, Algorithm + Lambda)
├── problem3.cpp          ← Problem 3 구현 (Factory Method Pattern) — 단독 컴파일
├── test13.sh             ← 채점 스크립트 (macOS / Linux)
├── test13.bat            ← 채점 스크립트 (Windows)
└── Test/
    ├── case1.txt         ← 테스트 케이스 1 입력 ([Problem n] 구역별 입력)
    ├── case2.txt         ← 테스트 케이스 2 입력
    ├── case3.txt         ← 테스트 케이스 3 입력
    ├── expected1.txt     ← 테스트 케이스 1 기대 출력
    ├── expected2.txt     ← 테스트 케이스 2 기대 출력
    ├── expected3.txt     ← 테스트 케이스 3 기대 출력
    └── expected_p3.txt   ← Problem 3 기대 출력
```

---

## 문제 1 — Lambda Expression (`problem1.cpp`)

**컴파일 및 실행**

```bash
g++ -std=c++17 -DPROBLEM=1 main.cpp problem1.cpp -o p1
./p1 Test/case1.txt
```

runner 안의 `auto xxx = /* TODO */;` 를 **Lambda Expression** 으로 채우세요.
TODO 가 아닌 줄은 수정하지 않습니다.

```cpp
[capture clause](parameters) mutable -> return_type { function_body; }
```

**[Part 1] 기본 문법 — Parameter 와 Return Value**

| Lambda | 동작 | 확인하는 개념 |
|---|---|---|
| `greet` | `greet("Alice")` → `Hello, Alice!` 출력 | Parameter, 반환값 없음 |
| `add` | `add(40, 2)` → `42` | 반환 타입 추론 |
| `divide` | `divide(7, 2)` → `3.5`, `divide(7, 0)` → `0` | 반환 타입 |

**[Part 2] Capture by Value / Value + mutable / Reference**

runner 는 Lambda 를 정의한 뒤 `counter` 의 값을 바꾸고, 각 Lambda 를 두 번씩 호출합니다.

| Lambda | Capture | 본문 |
|---|---|---|
| `byValue` | `counter` 를 Capture by Value | `counter + step` 반환 (변경 X) |
| `byValueMutable` | `counter` 를 Capture by Value + `mutable` | `counter += step` 후 `counter` 반환 |
| `byReference` | `counter` 를 Capture by Reference | `counter += step` 후 `counter` 반환 |

**[Part 3] Default Capture — `[=]` / `[&]`**

| Lambda | Capture | 본문 |
|---|---|---|
| `bonusCopy` | `[=]` | `score + bonus` 반환 |
| `bonusRef` | `[&]` | `score + bonus` 반환 |
| `record` | `[&]` | `total += score`, `recorded` 1 증가 |

**기대 출력 — case1 기준**

```
=== Problem 1: Lambda Expression ===
[Part 1] Basic syntax
Hello, Alice!
add(7, 2) = 9
divide(7, 2) = 3.5
divide(7, 0) = 0
[Part 2] Capture: value / value + mutable / reference
defined with counter = 10, step = 5
counter changed to 100
byValue        : 15 15 | counter = 100
byValueMutable : 15 20 | counter = 100
byReference    : 105 110 | counter = 110
[Part 3] Default capture: [=] / [&]
defined with bonus = 5
bonus changed to 10
80 -> [=] 85, [&] 90
95 -> [=] 100, [&] 105
72 -> [=] 77, [&] 82
total = 277, recorded = 3, average = 92.3333
```

---

## 문제 2 — STL Containers, Algorithm 과 Lambda Expression (`problem2.cpp`)

**컴파일 및 실행**

```bash
g++ -std=c++17 -DPROBLEM=2 main.cpp problem2.cpp -o p2
./p2 Test/case1.txt
```

**상황** — 과제 제출 기록이 제출 순서대로 들어옵니다. 같은 학생이 여러 번 다시 제출할 수 있습니다.
이 기록을 **목적에 맞는 Container** 에 담고, **STL Algorithm + Lambda** 로 처리합니다.

| 목적 | Container |
|---|---|
| 제출한 학생의 학번 목록 (중복 없이) | `set<int>` |
| 학번으로 학생의 최고 기록 찾기 | `map<int, Student>` |
| 성적 / 이름 등 여러 기준으로 정렬 | `vector<Student>` |

**규칙**
- 함수 안에서 `for` / `while` 반복문을 직접 작성하지 말고, **Container 의 Member Function** 과 **STL Algorithm + Lambda** 로 구현합니다.
- 별도의 Functor Class 를 만들지 말고, 비교 / 변환 기준은 **Lambda** 로 작성합니다.

**구현할 함수**

| Part | 함수 | 동작 | 사용할 기능 |
|---|---|---|---|
| A | `collectIds` | 제출한 학번을 중복 없이 수집 | `for_each`, `set::insert` |
| A | `keepBest` | 학번별 최고 점수 기록 저장 | `for_each`, `map::find`, `map::operator[]` |
| A | `toVector` | map 의 Student 를 학번 순으로 vector 에 복사 | `transform` |
| B | `sortByScore` | 성적 내림차순, 같으면 학번 오름차순 (`ByScore` 와 같은 기준) | `sort` + Lambda |
| B | `sortByName` | 이름 오름차순, 같으면 학번 오름차순 | `sort` + Lambda |
| B | `highest` | 최고 성적 학생 (여러 명이면 앞쪽 학생) | `max_element` + Lambda |
| B | `closestTo` | 성적이 target 에 가장 가까운 학생 (여러 명이면 앞쪽 학생) | `min_element` + Capture |
| C | `applyBonus` | 가산점 적용 (maxScore 상한), 순서 유지 | `transform` + Capture, `min` |
| C | `findById` | 학번으로 검색, 없으면 `nullptr` | `map::find` |
| C | `rankOf` | 성적순 vector 에서 몇 번째인지 (1부터, 없으면 0) | `transform`, `std::find` |

**기대 출력 — case1 기준**

```
=== Problem 2: STL Containers & Algorithms ===
[records: vector<Student>]
Charlie 20240004 70
Alice 20240003 92
Bob 20240001 85
Charlie 20240004 85
David 20240002 52
Bob 20240001 80
Eve 20240005 97
[collectIds: set<int>]
5 students: 20240001 20240002 20240003 20240004 20240005
[keepBest: map<int, Student>]
20240001 -> Bob 85
20240002 -> David 52
20240003 -> Alice 92
20240004 -> Charlie 85
20240005 -> Eve 97
[sortByScore: Lambda vs ByScore Functor]
Eve 20240005 97
Alice 20240003 92
Bob 20240001 85
Charlie 20240004 85
David 20240002 52
same as ByScore: yes
[sortByName]
Alice 20240003 92
Bob 20240001 85
Charlie 20240004 85
David 20240002 52
Eve 20240005 97
[highest / closestTo]
highest: Eve 20240005 97
closest to 80: Bob 20240001 85
[applyBonus: +5, max 100]
Eve 20240005 100
Alice 20240003 97
Bob 20240001 90
Charlie 20240004 90
David 20240002 57
[ranking after bonus]
Eve 20240005 100
Alice 20240003 97
Bob 20240001 90
Charlie 20240004 90
David 20240002 57
ranking changed: no
[findById / rankOf]
20240004 -> Charlie 85, rank 4 -> 4
20240002 -> David 52, rank 5 -> 5
20249999 -> not found
```

---

## 문제 3 — Factory Method Pattern: Character Creator (`problem3.cpp`)

**컴파일 및 실행**

```bash
g++ -std=c++17 -o problem3 problem3.cpp
./problem3
```

지난 실습의 게임 캐릭터(`Character`, `Knight`, `Wizard`, `Archer`) 에 **Factory Method Pattern** 을 적용합니다.

**클래스 구성** (괄호 안은 강의 자료의 Pizza 예제)

| Class | 역할 | 제공 여부 |
|---|---|---|
| `Character` | Product (`Pizza`) | 제공 |
| `Knight`, `Wizard`, `Archer`, `Healer` | Concrete Product (`NYStyleCheesePizza` 등) | 제공 |
| `CharacterCreator` | Creator (`PizzaStore`) — `play()` 제공, **Factory Method 선언은 TODO** | 일부 제공 |
| `KnightCreator`, `WizardCreator`, `ArcherCreator` | Concrete Creator (`NYPizzaStore` 등) | **구현** |
| `HealerCreator` | 새로 추가하는 Concrete Creator | **구현** |

**구현할 항목**

1. `CharacterCreator` 에 Factory Method `createCharacter()` 를 **Pure Virtual Function** 으로 선언
   (Parameter 없음, `Character*` 반환, `protected`)
2. Concrete Creator 에서 `createCharacter()` 를 Overriding 하여 아래 Object 를 생성

   | Concrete Creator | 생성하는 Object |
   |---|---|
   | `KnightCreator` | `Knight("Arthur", 120, 15)` |
   | `WizardCreator` | `Wizard("Merlin", 80, 30)` |
   | `ArcherCreator` | `Archer("Robin", 100, 20)` |
   | `HealerCreator` | `Healer("Mercy", 90, 8)` |

3. `play()` 는 다시 구현하지 않습니다. 모든 Concrete Creator 가 Base Class 의 `play()` 를 재사용합니다.

**기대 출력**

```
=== Problem 3: Factory Method Pattern ===
[Part 1] Concrete Creators
[play] Knight created
Knight | Name: Arthur | HP: 120
Knight Arthur attacks with sword! Deals 15 damage.
[Knight] destructor: Arthur
[Character] destructor: Arthur
[play] Wizard created
Wizard | Name: Merlin | HP: 80
Wizard Merlin casts a spell! Deals 30 damage.
[Wizard] destructor: Merlin
[Character] destructor: Merlin
[play] Archer created
Archer | Name: Robin | HP: 100
Archer Robin shoots an arrow! Deals 20 damage.
[Archer] destructor: Robin
[Character] destructor: Robin
[Part 2] Creator Interface
[play] Archer created
Archer | Name: Robin | HP: 100
Archer Robin shoots an arrow! Deals 20 damage.
[Archer] destructor: Robin
[Character] destructor: Robin
[play] Knight created
Knight | Name: Arthur | HP: 120
Knight Arthur attacks with sword! Deals 15 damage.
[Knight] destructor: Arthur
[Character] destructor: Arthur
[play] Wizard created
Wizard | Name: Merlin | HP: 80
Wizard Merlin casts a spell! Deals 30 damage.
[Wizard] destructor: Merlin
[Character] destructor: Merlin
[Part 3] Extension: HealerCreator
[play] Healer created
Healer | Name: Mercy | HP: 90
Healer Mercy swings a staff! Deals 8 damage.
[Healer] destructor: Mercy
[Character] destructor: Mercy
```

---

## 테스트 방법

```bash
# macOS / Linux
bash test13.sh
```

```bat
rem Windows
test13.bat
```

문제별로 `PASS` / `FAIL` 을 출력합니다.

| 문제 | 채점 방식 |
|---|---|
| Problem 1 ~ 2 | `main.cpp + problem{n}.cpp` 컴파일, 테스트 케이스 3개 비교 |
| Problem 3 | `problem3.cpp` 단독 컴파일, 고정 출력 비교 |

- `test13.sh` 와 GitHub Actions 는 Problem 1 ~ 2 를 문제별로 따로 컴파일하므로, 한 문제의 컴파일 에러가 다른 문제의 채점에 영향을 주지 않습니다.
- `test13.bat` 은 `problem1.cpp`, `problem2.cpp` 를 함께 컴파일하므로, 한 문제라도 컴파일되지 않으면 두 문제 모두 `FAIL` 로 표시됩니다.
- GitHub Actions 는 AddressSanitizer(`-fsanitize=address`) 로 컴파일하므로, 메모리 누수나 잘못된 메모리 접근이 있으면 실패할 수 있습니다.

---

## 제출 방법 (git)

```bash
git add problem1.cpp problem2.cpp problem3.cpp
git commit -m "학번 이름"
git push
```

- push 후 저장소의 **Actions 탭** 에서 자동 채점 결과를 확인할 수 있습니다.
- 마감 전까지 몇 번이든 다시 제출할 수 있습니다.
