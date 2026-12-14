#!/usr/bin/env bash
set -e
mkdir -p build data
g++ -std=c++11 -O2 -Wall -Wextra -pedantic -Iinclude tests/benchmark_tuan9.cpp src/cay_avl.cpp src/cay_do_den.cpp src/bangbam_docgia.cpp -o build/benchmark_tuan9
./build/benchmark_tuan9 "${1:-10000}"
