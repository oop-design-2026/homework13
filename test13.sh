#!/bin/bash
# Homework 13 — 문제별 채점
#   Problem 1~2 : main.cpp + problem{n}.cpp 문제별 컴파일, 3개 테스트 케이스 자동 채점
#   Problem 3   : problem3.cpp 단독 컴파일, 고정 출력 자동 채점

# ─────────────────────────────────────────────────────────────
# Problem 1~2 : 문제별로 따로 컴파일 (main.cpp + problem{n}.cpp, -DPROBLEM=n)
#   한 문제가 컴파일되지 않아도 나머지 문제는 채점됩니다.
#   각 테스트 케이스의 출력은 Problem 1 → 2 순서로 output{j}.txt 에 이어 붙입니다.
# ─────────────────────────────────────────────────────────────
for i in 1 2; do
    g++ -DPROBLEM=$i main.cpp problem${i}.cpp -o hw13_p${i} -std=c++17 -g || rm -f hw13_p${i}
done

for j in 1 2 3; do
    : > Test/output${j}.txt
    for i in 1 2; do
        if [ -x hw13_p${i} ]; then
            ./hw13_p${i} Test/case${j}.txt >> Test/output${j}.txt 2>/dev/null \
                || echo "=== Problem $i: (run error)" >> Test/output${j}.txt
        else
            echo "=== Problem $i: (compile error)" >> Test/output${j}.txt
        fi
    done
done
rm -f hw13_p1 hw13_p2

extract() {
    local file=$1 i=$2 next=$((i + 1))
    if [ $i -lt 2 ]; then
        awk "/=== Problem $i:/{f=1} /=== Problem $next:/{if(f) exit} f{print}" "$file" | tr -d '\r'
    else
        awk "/=== Problem $i:/{f=1} f{print}" "$file" | tr -d '\r'
    fi
}

check12() {
    local i=$1
    for j in 1 2 3; do
        [ "$(extract Test/output${j}.txt $i)" = "$(extract Test/expected${j}.txt $i)" ] || return 1
    done
}

for i in 1 2; do
    if check12 $i; then
        echo "Problem $i: PASS"
    else
        echo "Problem $i: FAIL"
    fi
done

# ─────────────────────────────────────────────────────────────
# Problem 3 : 단독 컴파일 후 고정 출력 비교
# ─────────────────────────────────────────────────────────────
for i in 3; do
    g++ problem${i}.cpp -o hw13_p${i} -std=c++17 -g
    if [ $? -ne 0 ]; then
        echo "Problem $i: FAIL"
        continue
    fi
    ./hw13_p${i} > Test/output_p${i}.txt 2>/dev/null
    if [ $? -ne 0 ]; then
        echo "Problem $i: FAIL"
        rm -f hw13_p${i}
        continue
    fi
    rm -f hw13_p${i}

    if [ "$(tr -d '\r' < Test/output_p${i}.txt)" = "$(tr -d '\r' < Test/expected_p${i}.txt)" ]; then
        echo "Problem $i: PASS"
    else
        echo "Problem $i: FAIL"
    fi
done
