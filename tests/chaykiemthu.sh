#!/usr/bin/env bash
set -e
mkdir -p build data/nhatky data/saoluu
CXXFLAGS="-std=c++11 -Wall -Wextra -pedantic -Iinclude"
g++ $CXXFLAGS tests/test_tinh_nang.cpp src/phanquyen.cpp src/xuatcsv.cpp src/luutru.cpp -o build/test_tinh_nang
./build/test_tinh_nang
g++ $CXXFLAGS tests/test_tuan3.cpp src/cay_avl.cpp src/cay_bst.cpp -o build/test_tuan3
./build/test_tuan3
g++ $CXXFLAGS tests/test_tuan4.cpp src/bangbam_docgia.cpp -o build/test_tuan4
./build/test_tuan4
g++ $CXXFLAGS tests/test_tuan5.cpp src/danh_sach_phieumuon.cpp src/mang_dong.cpp src/luutru.cpp -o build/test_tuan5
./build/test_tuan5
g++ $CXXFLAGS tests/test_tuan6.cpp src/nghiepvu_muontra.cpp src/cay_avl.cpp src/bangbam_docgia.cpp src/danh_sach_phieumuon.cpp -o build/test_tuan6
./build/test_tuan6
g++ $CXXFLAGS tests/test_tuan7.cpp src/dothi_sach.cpp src/thongke.cpp src/luutru.cpp -o build/test_tuan7
./build/test_tuan7
g++ $CXXFLAGS tests/test_tuan8.cpp src/cay_do_den.cpp -o build/test_tuan8
./build/test_tuan8
g++ $CXXFLAGS tests/test_du_lieu_mau.cpp src/luutru.cpp -o build/test_du_lieu_mau
./build/test_du_lieu_mau
g++ $CXXFLAGS tests/test_tuan9.cpp src/cay_avl.cpp src/cay_do_den.cpp src/bangbam_docgia.cpp src/phanquyen.cpp -o build/test_tuan9
./build/test_tuan9
g++ $CXXFLAGS tests/test_sao_luu.cpp src/luutru.cpp -o build/test_sao_luu
./build/test_sao_luu
echo "TAT CA KIEM THU TU TINH NANG DEN TUAN 9 DA DAT."
