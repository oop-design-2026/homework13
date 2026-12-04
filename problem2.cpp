/*
 * Problem 2: STL Containers, Algorithm 과 Lambda Expression
 * 학번:
 * 이름:
 *
 *
 * ─────────────────────────────────────────────────────────────
 * [상황]
 *   과제 제출 기록(records) 이 제출한 순서대로 들어옵니다.
 *   같은 학생이 여러 번 다시 제출할 수 있으므로, 같은 학번이 여러 번 나올 수 있습니다.
 *
 *     Charlie 20240004 70      ← 첫 제출
 *     Alice   20240003 92
 *     Charlie 20240004 85      ← 재제출 (점수가 더 높음)
 *     ...
 *
 *   이 기록을 목적에 맞는 Container 에 담고, STL Algorithm + Lambda 로 처리합니다.
 *
 *     목적                                  | Container
 *     --------------------------------------+-------------------------
 *     제출한 학생의 학번 (중복 없이, 정렬)        | set<int>
 *     학번으로 학생의 최고 기록을 찾기            | map<int, Student>
 *     성적 / 이름 등 여러 기준으로 다시 정렬       | vector<Student>
 *
 * [규칙]
 *   - 아래 10개 함수의 TODO 를 구현하세요. 함수의 Signature 는 바꾸지 마세요.
 *   - 함수 안에서 for / while 반복문을 직접 작성하지 마세요.
 *     Container 의 Member Function 과 STL Algorithm + Lambda 로 구현합니다.
 *     (각 함수 설명의 "사용:" 에 적힌 기능을 사용하세요.)
 *   - 별도의 Functor Class 를 만들지 말고, 필요한 비교 / 변환 기준은 Lambda 로 작성하세요.
 *   - 제공 코드와 runner 는 수정하지 마세요.
 * ─────────────────────────────────────────────────────────────
 */
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <cstdlib>
using namespace std;

// ── 제공 (수정하지 마세요) ──────────────────────────────────────
struct Student {
    string name;
    int    id    = 0;
    int    score = 0;
};

// 지난주(Problem 2) 에 만든 Comparison Functor 입니다.
// 성적 내림차순, 성적이 같으면 학번 오름차순.
// runner 는 이 Functor 로 정렬한 결과와 여러분의 Lambda 로 정렬한 결과를 비교합니다.
struct ByScore {
    bool operator()(const Student& a, const Student& b) const {
        if (a.score != b.score) return a.score > b.score;
        return a.id < b.id;
    }
};

// for_each + Lambda 사용 예시 — 한 줄에 한 명씩 "이름 학번 성적" 출력
void printStudents(const vector<Student>& v) {
    for_each(v.begin(), v.end(), [](const Student& s) {
        cout << s.name << " " << s.id << " " << s.score << "\n";
    });
}


// ════════════════════════════════════════════════════════════════
//   [Part A] Container 선택과 Member Function
// ════════════════════════════════════════════════════════════════

// A-1. collectIds
//   제출 기록에 등장한 학번을 "중복 없이" 모아 반환합니다.
//   사용: for_each, set::insert
set<int> collectIds(const vector<Student>& records) {
    // TODO
    return {};
}

// A-2. keepBest
//   학번을 Key 로, 그 학생의 "가장 높은 점수의 제출 기록" 을 Value 로 저장합니다.
//   - 처음 등장한 학번이면 저장합니다.
//   - 이미 있는 학번이면, 새 기록의 점수가 더 높을 때만 교체합니다. (같으면 기존 유지)
//   사용: for_each, map::find, map::operator[]
map<int, Student> keepBest(const vector<Student>& records) {
    // TODO
    return {};
}

// A-3. toVector
//   map 에 저장된 Student 들을 학번 순서 그대로 vector 로 옮깁니다.
//   사용: transform
vector<Student> toVector(const map<int, Student>& best) {
    // TODO
    return {};
}


// ════════════════════════════════════════════════════════════════
//   [Part B] Functor 대신 Lambda — sort / max_element / min_element
// ════════════════════════════════════════════════════════════════

// B-1. sortByScore
//   제공된 ByScore Functor 와 "같은 기준" 으로 정렬합니다.
//   (성적 내림차순, 같으면 학번 오름차순)
//   사용: sort + Lambda Comparator   (ByScore 를 사용하지 마세요)
void sortByScore(vector<Student>& v) {
    // TODO
}

// B-2. sortByName
//   이름 오름차순, 이름이 같으면 학번 오름차순으로 정렬합니다.
//   사용: sort + Lambda Comparator
void sortByName(vector<Student>& v) {
    // TODO
}

// B-3. highest
//   성적이 가장 높은 학생을 반환합니다. (v 는 비어 있지 않습니다.)
//   최고 성적이 여러 명이면 v 에서 "앞쪽에 있는" 학생을 반환합니다.
//   사용: max_element + Lambda Comparator
//   - max_element 는 iterator 를 반환합니다.
//   - Comparator 는 "a 가 b 보다 작다" 를 판단해야 합니다.
//     같은 값일 때 true 를 반환하면 어떤 학생이 선택될지 생각해 보세요.
Student highest(const vector<Student>& v) {
    // TODO
    return {};
}

// B-4. closestTo
//   성적이 target 에 가장 가까운(차이의 절댓값이 가장 작은) 학생을 반환합니다.
//   가장 가까운 학생이 여러 명이면 v 에서 앞쪽에 있는 학생을 반환합니다.
//   사용: min_element + target 을 Capture 한 Lambda, abs()
//   - 지난주 CloserTo(target) Functor 는 target 을 Member Variable 로 기억했습니다.
//     Lambda 에서는 무엇이 Member Variable 의 역할을 대신할까요?
Student closestTo(const vector<Student>& v, int target) {
    // TODO
    return {};
}


// ════════════════════════════════════════════════════════════════
//   [Part C] Capture 로 Algorithm 의 동작 바꾸기 / 검색
// ════════════════════════════════════════════════════════════════

// C-1. applyBonus
//   모든 학생에게 bonus 점을 더한 "새 vector" 를 반환합니다. (원본 v 는 그대로)
//   단, 점수는 maxScore 를 넘을 수 없습니다.     예) 97 + 5, max 100 → 100
//   순서는 v 와 같아야 합니다. (다시 정렬하지 마세요.)
//   사용: transform + bonus, maxScore 를 Capture 한 Lambda, min()
//   - Lambda 는 Student 를 받아 점수가 바뀐 Student 를 반환합니다.
vector<Student> applyBonus(const vector<Student>& v, int bonus, int maxScore) {
    // TODO
    return {};
}

// C-2. findById
//   학번으로 학생의 최고 기록을 찾아 그 Student 의 주소를 반환합니다.
//   없으면 nullptr 를 반환합니다.
//   사용: map::find   (Member Function — std::find 나 반복문으로 찾지 마세요)
const Student* findById(const map<int, Student>& best, int id) {
    // TODO
    return nullptr;
}

// C-3. rankOf
//   ranked 는 성적 순으로 정렬된 vector 입니다.
//   학번이 id 인 학생이 몇 번째(1부터 시작) 에 있는지 반환합니다. 없으면 0.
//   사용: transform, std::find, iterator 연산
//   1) transform 으로 ranked 에서 학번만 뽑아 vector<int> 를 만듭니다.
//   2) std::find(begin, end, id) 로 위치(iterator) 를 찾습니다.
//   3) (찾은 iterator - begin) 으로 몇 번째인지 계산합니다.
//   - 등수는 "순서" 의 정보이므로 Key 로 정렬된 map 으로는 알 수 없습니다.
int rankOf(const vector<Student>& ranked, int id) {
    // TODO
    return 0;
}


// ── runner (수정하지 마세요) ───────────────────────────────────
static void printOne(const char* label, const Student& s) {
    cout << label << s.name << " " << s.id << " " << s.score << "\n";
}

void runProblem2(istream& in) {
    cout << "=== Problem 2: STL Containers & Algorithms ===" << "\n";

    int n;
    in >> n;
    vector<Student> records;
    for (int i = 0; i < n; i++) {
        string name; int id, score;
        in >> name >> id >> score;
        records.push_back(Student{name, id, score});
    }
    int bonus, maxScore, target, q;
    in >> bonus >> maxScore >> target >> q;
    vector<int> queries(q);
    for (auto& id : queries) in >> id;

    cout << "[records: vector<Student>]" << "\n";
    printStudents(records);

    // [Part A] Container 선택
    cout << "[collectIds: set<int>]" << "\n";
    set<int> ids = collectIds(records);
    cout << ids.size() << " students:";
    for (auto it = ids.begin(); it != ids.end(); ++it)
        cout << " " << *it;
    cout << "\n";

    cout << "[keepBest: map<int, Student>]" << "\n";
    map<int, Student> best = keepBest(records);
    for (auto it = best.begin(); it != best.end(); ++it)
        cout << it->first << " -> " << it->second.name << " " << it->second.score << "\n";

    vector<Student> students = toVector(best);

    // [Part B] Functor 대신 Lambda
    cout << "[sortByScore: Lambda vs ByScore Functor]" << "\n";
    vector<Student> ranked = students;
    vector<Student> byFunctor = students;
    sortByScore(ranked);
    sort(byFunctor.begin(), byFunctor.end(), ByScore());
    printStudents(ranked);
    auto sameId = [](const Student& x, const Student& y) { return x.id == y.id; };
    bool same = ranked.size() == byFunctor.size() &&
                equal(ranked.begin(), ranked.end(), byFunctor.begin(), sameId);
    cout << "same as ByScore: " << (same ? "yes" : "no") << "\n";

    cout << "[sortByName]" << "\n";
    vector<Student> byName = ranked;
    sortByName(byName);
    printStudents(byName);

    cout << "[highest / closestTo]" << "\n";
    printOne("highest: ", highest(students));
    cout << "closest to " << target << ": ";
    printOne("", closestTo(students, target));

    // [Part C] Capture
    cout << "[applyBonus: +" << bonus << ", max " << maxScore << "]" << "\n";
    vector<Student> finals = applyBonus(ranked, bonus, maxScore);
    printStudents(finals);

    cout << "[ranking after bonus]" << "\n";
    sortByScore(finals);
    printStudents(finals);
    if (ranked.size() == finals.size()) {
        auto mis = mismatch(ranked.begin(), ranked.end(), finals.begin(), sameId);
        if (mis.first == ranked.end())
            cout << "ranking changed: no" << "\n";
        else
            cout << "ranking changed: yes (rank " << (mis.first - ranked.begin()) + 1 << ": "
                 << mis.first->name << " -> " << mis.second->name << ")" << "\n";
    }

    cout << "[findById / rankOf]" << "\n";
    for (int id : queries) {
        const Student* s = findById(best, id);
        if (s == nullptr) {
            cout << id << " -> not found" << "\n";
            continue;
        }
        cout << id << " -> " << s->name << " " << s->score
             << ", rank " << rankOf(ranked, id) << " -> " << rankOf(finals, id) << "\n";
    }
}
// ─────────────────────────────────────────────────────────────
