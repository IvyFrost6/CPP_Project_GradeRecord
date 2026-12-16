@echo off
g++ -std=c++11 -Wall -Wextra -pedantic Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp Persistence.cpp Menu.cpp main.cpp -o GradeRecords.exe
exit /b %errorlevel%
