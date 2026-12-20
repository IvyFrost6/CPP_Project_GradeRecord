@echo off
setlocal

cd /d "%~dp0" || exit /b 1

set "FLAGS=-std=c++11 -Wall -Wextra -pedantic -I."

echo ================================
echo Running Member A Tests
echo ================================

g++ %FLAGS% tests/test_A.cpp Student.cpp Course.cpp -o test_A.exe
if errorlevel 1 exit /b 1

test_A.exe
if errorlevel 1 exit /b 1

echo ================================
echo Running Member B Tests
echo ================================

g++ %FLAGS% tests/test_B.cpp Student.cpp Course.cpp GradeRecord.cpp -o test_B.exe
if errorlevel 1 exit /b 1

test_B.exe
if errorlevel 1 exit /b 1

echo ================================
echo Running Member C Tests
echo ================================

g++ %FLAGS% tests/test_C.cpp Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp -o test_C.exe
if errorlevel 1 exit /b 1

test_C.exe
if errorlevel 1 exit /b 1

echo ================================
echo All automated tests passed!
echo ================================

exit /b 0