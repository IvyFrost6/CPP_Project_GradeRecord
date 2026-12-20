@echo off
setlocal

cd /d "%~dp0" || exit /b 1

set "FLAGS=-std=c++11 -Wall -Wextra -pedantic -I. -UNDEBUG"
set "A_SOURCES=tests/test_A.cpp Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp Persistence.cpp"

echo [1/4] Member A - TA01-TA12
echo The two rename checks marked NOT RUN here run in step 2.
g++ %FLAGS% %A_SOURCES% -o test_A.exe || exit /b 1
.\test_A.exe || exit /b 1

echo [2/4] Member A - rerun with TA12 rename and restore checks
g++ %FLAGS% -DA_RENAME_LOCK_TEST -Wl,--wrap=rename %A_SOURCES% -o test_A_locks.exe || exit /b 1
.\test_A_locks.exe || exit /b 1

echo [3/4] Member B - TB01-TB09
g++ %FLAGS% tests/test_B.cpp Student.cpp Course.cpp GradeRecord.cpp -o test_B.exe || exit /b 1
.\test_B.exe || exit /b 1

echo [4/4] Member C - TC01-TC15
g++ %FLAGS% tests/test_C.cpp Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp -o test_C.exe || exit /b 1
.\test_C.exe || exit /b 1

echo All automated suites passed. CLI and system checks are separate.
exit /b 0
