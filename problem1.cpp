/*
 * Problem 1: Lambda Expression
 * 학번:
 * 이름:
 *
 *
 * ─────────────────────────────────────────────────────────────
 * runner 안의  auto xxx = / * TODO * / ;  부분을 Lambda Expression 으로 채우세요.
 * TODO 가 아닌 줄은 수정하지 마세요.
 * (모든 TODO 를 채우기 전에는 컴파일되지 않습니다.)
 *
 * Lambda 문법:
 *     [capture clause](parameters) mutable -> return_type { function_body; }
 * ─────────────────────────────────────────────────────────────
 */
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ── runner (TODO 부분만 작성하세요) ─────────────────────────────
void runProblem1(istream& in) {
    cout << "=== Problem 1: Lambda Expression ===" << "\n";

    string name;
    int a, b;
    int start, step, changed;
    int bonus, newBonus;
    int n;
    in >> name >> a >> b;
    in >> start >> step >> changed;
    in >> bonus >> newBonus >> n;
    vector<int> scores(n);
    for (auto& s : scores) in >> s;


    // ════════════════════════════════════════════════════════════
    //   [Part 1] Lambda 의 기본 문법 — Parameter 와 Return Value
    // ════════════════════════════════════════════════════════════
    cout << "[Part 1] Basic syntax" << "\n";

    // TODO 1-1: greet
    //   string 하나를 받아 "Hello, <name>!" 한 줄을 출력합니다. (반환값 없음)
    //     greet("Alice");   →  Hello, Alice!
    auto greet = /* TODO */;

    // TODO 1-2: add
    //   int 두 개를 받아 합을 반환합니다.
    //   반환 타입은 쓰지 말고 컴파일러가 추론하게 하세요.
    //     add(40, 2)  →  42
    auto add = /* TODO */;

    // TODO 1-3: divide
    //   int 두 개 x, y 를 받아 x / y 를 실수(double) 로 반환합니다.
    //   단, y 가 0 이면  return 0;  으로 0 을 반환합니다.
    //     divide(7, 2) → 3.5,   divide(7, 0) → 0
    auto divide = /* TODO */;

    greet(name);
    cout << "add(" << a << ", " << b << ") = " << add(a, b) << "\n";
    cout << "divide(" << a << ", " << b << ") = " << divide(a, b) << "\n";
    cout << "divide(" << a << ", 0) = " << divide(a, 0) << "\n";


    // ════════════════════════════════════════════════════════════
    //   [Part 2] Capture by Value / Value + mutable / Reference
    //
    //   세 Lambda 는 모두 Parameter 없이 호출되고 int 를 반환합니다.
    //   step 은 세 Lambda 모두 Capture by Value 로 캡처합니다.
    //   counter 를 캡처하는 방법만 서로 다릅니다.
    //   ( [=] / [&] 가 아니라  [counter]  /  [&counter]  처럼 변수 이름을 직접 쓰세요. )
    // ════════════════════════════════════════════════════════════
    cout << "[Part 2] Capture: value / value + mutable / reference" << "\n";

    int counter = start;

    // TODO 2-1: byValue — Capture by Value
    //   counter + step 을 반환합니다. counter 는 변경하지 않습니다.
    auto byValue = /* TODO */;

    // TODO 2-2: byValueMutable — Capture by Value + mutable
    //   counter 를 step 만큼 증가시킨 뒤, 증가된 counter 를 반환합니다.
    auto byValueMutable = /* TODO */;

    // TODO 2-3: byReference — Capture by Reference
    //   counter 를 step 만큼 증가시킨 뒤, 증가된 counter 를 반환합니다.
    //   (본문은 2-2 와 같고, Capture 방법만 다릅니다.)
    auto byReference = /* TODO */;

    cout << "defined with counter = " << counter << ", step = " << step << "\n";
    counter = changed;                       // ← Lambda 를 정의한 "후" 에 원본을 변경
    cout << "counter changed to " << counter << "\n";

    int v1 = byValue();
    int v2 = byValue();
    cout << "byValue        : " << v1 << " " << v2 << " | counter = " << counter << "\n";

    int m1 = byValueMutable();
    int m2 = byValueMutable();
    cout << "byValueMutable : " << m1 << " " << m2 << " | counter = " << counter << "\n";

    int r1 = byReference();
    int r2 = byReference();
    cout << "byReference    : " << r1 << " " << r2 << " | counter = " << counter << "\n";


    // ════════════════════════════════════════════════════════════
    //   [Part 3] Default Capture — [=] / [&]
    //
    //   변수 이름을 나열하지 말고 Default Capture 를 사용하세요.
    // ════════════════════════════════════════════════════════════
    cout << "[Part 3] Default capture: [=] / [&]" << "\n";

    int total = 0;
    int recorded = 0;

    // TODO 3-1: bonusCopy — [=] 사용
    //   int score 를 받아 score + bonus 를 반환합니다.
    auto bonusCopy = /* TODO */;

    // TODO 3-2: bonusRef — [&] 사용
    //   int score 를 받아 score + bonus 를 반환합니다. (본문은 3-1 과 같음)
    auto bonusRef = /* TODO */;

    // TODO 3-3: record — [&] 사용
    //   int score 를 받아 total 에 더하고, recorded 를 1 증가시킵니다. (반환값 없음)
    auto record = /* TODO */;

    cout << "defined with bonus = " << bonus << "\n";
    bonus = newBonus;                        // ← Lambda 를 정의한 "후" 에 원본을 변경
    cout << "bonus changed to " << bonus << "\n";

    for (int s : scores) {
        cout << s << " -> [=] " << bonusCopy(s) << ", [&] " << bonusRef(s) << "\n";
        record(bonusRef(s));
    }
    cout << "total = " << total << ", recorded = " << recorded
         << ", average = " << divide(total, recorded) << "\n";
}
// ─────────────────────────────────────────────────────────────
