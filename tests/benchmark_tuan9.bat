@echo off
setlocal
if not exist build mkdir build
if not exist data mkdir data
set SO_LUONG=%1
if "%SO_LUONG%"=="" set SO_LUONG=10000
echo Dang bien dich chuong trinh benchmark...
g++ -std=c++11 -O2 -Wall -Wextra -pedantic -Iinclude tests\benchmark_tuan9.cpp src\cay_avl.cpp src\cay_do_den.cpp src\bangbam_docgia.cpp -o build\benchmark_tuan9.exe
if errorlevel 1 exit /b 1
echo Dang do hieu nang voi %SO_LUONG% ban ghi...
build\benchmark_tuan9.exe %SO_LUONG%
if errorlevel 1 exit /b 1
