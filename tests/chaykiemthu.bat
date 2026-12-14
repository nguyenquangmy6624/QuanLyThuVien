@echo off
setlocal
if not exist build mkdir build
if not exist data mkdir data

echo [1/10] Kiem thu tinh nang dang nhap/quyen va CSV...
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude tests\test_tinh_nang.cpp src\phanquyen.cpp src\xuatcsv.cpp src\luutru.cpp -o build\test_tinh_nang.exe
if errorlevel 1 exit /b 1
build\test_tinh_nang.exe
if errorlevel 1 exit /b 1

echo [2/10] Kiem thu AVL va BST (Tuan 3)...
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude tests\test_tuan3.cpp src\cay_avl.cpp src\cay_bst.cpp -o build\test_tuan3.exe
if errorlevel 1 exit /b 1
build\test_tuan3.exe
if errorlevel 1 exit /b 1

echo [3/10] Kiem thu Hash Table (Tuan 4)...
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude tests\test_tuan4.cpp src\bangbam_docgia.cpp -o build\test_tuan4.exe
if errorlevel 1 exit /b 1
build\test_tuan4.exe
if errorlevel 1 exit /b 1

echo [4/10] Kiem thu LinkedList, Dynamic Array, File I/O (Tuan 5)...
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude tests\test_tuan5.cpp src\danh_sach_phieumuon.cpp src\mang_dong.cpp src\luutru.cpp -o build\test_tuan5.exe
if errorlevel 1 exit /b 1
build\test_tuan5.exe
if errorlevel 1 exit /b 1

echo [5/10] Kiem thu muon-tra va tinh phat (Tuan 6)...
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude tests\test_tuan6.cpp src\nghiepvu_muontra.cpp src\cay_avl.cpp src\bangbam_docgia.cpp src\danh_sach_phieumuon.cpp -o build\test_tuan6.exe
if errorlevel 1 exit /b 1
build\test_tuan6.exe
if errorlevel 1 exit /b 1

echo [6/10] Kiem thu Graph BFS/DFS va thong ke (Tuan 7)...
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude tests\test_tuan7.cpp src\dothi_sach.cpp src\thongke.cpp src\luutru.cpp -o build\test_tuan7.exe
if errorlevel 1 exit /b 1
build\test_tuan7.exe
if errorlevel 1 exit /b 1


echo [7/10] Kiem thu Cay Do-Den (Red-Black Tree) - Tuan 8...
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude tests\test_tuan8.cpp src\cay_do_den.cpp -o build\test_tuan8.exe
if errorlevel 1 exit /b 1
build\test_tuan8.exe
if errorlevel 1 exit /b 1

echo [8/10] Kiem tra bo du lieu mau (50 sach, 20 doc gia, 30 phieu)...
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude tests\test_du_lieu_mau.cpp src\luutru.cpp -o build\test_du_lieu_mau.exe
if errorlevel 1 exit /b 1
build\test_du_lieu_mau.exe
if errorlevel 1 exit /b 1

echo [9/10] Kiem thu mo rong va doi chieu CTDL (Tuan 9)...
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude tests\test_tuan9.cpp src\cay_avl.cpp src\cay_do_den.cpp src\bangbam_docgia.cpp src\phanquyen.cpp -o build\test_tuan9.exe
if errorlevel 1 exit /b 1
build\test_tuan9.exe
if errorlevel 1 exit /b 1

echo [10/10] Kiem thu sao luu du lieu theo ngay...
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude tests\test_sao_luu.cpp src\luutru.cpp -o build\test_sao_luu.exe
if errorlevel 1 exit /b 1
build\test_sao_luu.exe
if errorlevel 1 exit /b 1

echo.
echo TAT CA KIEM THU TU TINH NANG DEN TUAN 9 DA DAT.
