@echo off
setlocal enabledelayedexpansion

rem Homework 13 - 문제별 채점
rem   Problem 1~2 : main.cpp + problem1~2.cpp 통합 컴파일, 3개 테스트 케이스 자동 채점
rem   Problem 3   : problem3.cpp 단독 컴파일, 고정 출력 자동 채점

rem =============================================
rem Problem 1~2 : 통합 컴파일 후 테스트 케이스 실행
rem =============================================
g++ main.cpp problem1.cpp problem2.cpp ^
    -o hw13_main.exe -std=c++17

if errorlevel 1 (
    echo Problem 1: FAIL
    echo Problem 2: FAIL
    goto :problem3
)

set RUN_OK=1
for %%j in (1 2 3) do (
    .\hw13_main.exe Test\case%%j.txt > Test\output%%j.txt 2>nul

    if errorlevel 1 (
        echo Problem 1: FAIL
        echo Problem 2: FAIL
        set RUN_OK=0
        goto :after_run12
    )
)

:after_run12
del /q hw13_main.exe 2>nul

if "%RUN_OK%"=="1" (
    for %%i in (1 2) do (
        call :check12 %%i

        if errorlevel 1 (
            echo Problem %%i: FAIL
        ) else (
            echo Problem %%i: PASS
        )
    )
)

:problem3
rem =============================================
rem Problem 3 : 단독 컴파일 후 고정 출력 비교
rem =============================================
for %%i in (3) do (
    g++ problem%%i.cpp -o hw13_p%%i.exe -std=c++17 2>nul

    if errorlevel 1 (
        echo Problem %%i: FAIL ^(Compile Error^)
    ) else (
        .\hw13_p%%i.exe > Test\output_p%%i.txt 2>nul
        if errorlevel 1 (
            echo Problem %%i: FAIL ^(Runtime Error^)
            del /q hw13_p%%i.exe 2>nul
        ) else (
            del /q hw13_p%%i.exe 2>nul
            call :check3 %%i
            if errorlevel 1 (
                echo Problem %%i: FAIL
            ) else (
                echo Problem %%i: PASS
            )
        )
    )
)

exit /b


rem =============================================
rem Problem 1~2 : 문제 i가 3개 테스트 케이스를 모두 통과하는지 확인
rem =============================================
:check12

powershell -NoProfile -ExecutionPolicy Bypass -Command "$i=%1; function Extract($file,$num) { $lines=Get-Content $file; $result=@(); $found=$false; $next=$num+1; foreach($line in $lines) { if($line -match ('^=== Problem '+$num+':')) { $found=$true }; if($found -and $num -lt 2 -and $line -match ('^=== Problem '+$next+':')) { break }; if($found) { $result += $line } }; return [string]::Join([char]10,$result) }; foreach($j in 1,2,3) { $actual=Extract ('Test\output'+$j+'.txt') $i; $expected=Extract ('Test\expected'+$j+'.txt') $i; if($actual -ne $expected) { exit 1 } }; exit 0"

exit /b %errorlevel%


rem =============================================
rem Problem 3 : 단독 출력 전체 비교
rem =============================================
:check3

powershell -NoProfile -ExecutionPolicy Bypass -Command "$i=%1; $a=(Get-Content ('Test\output_p'+$i+'.txt')) -join [char]10; $e=(Get-Content ('Test\expected_p'+$i+'.txt')) -join [char]10; if($a -ne $e) { exit 1 }; exit 0"

exit /b %errorlevel%
