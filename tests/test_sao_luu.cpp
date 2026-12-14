#include "luutru.h"

#include <cassert>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main() {
    string loi;
    assert(saoLuuDuLieuTheoNgay(loi));

    time_t bayGio = time(NULL);
    tm* ngay = localtime(&bayGio);
    assert(ngay != NULL);
    char ngayThang[16];
    strftime(ngayThang, sizeof(ngayThang), "%Y%m%d", ngay);

    const char* tepCanCo[] = {
        "sach.dat", "docgia.dat", "phieumuon.dat", "lichsugiaodich.dat"
    };
    for (int i = 0; i < 4; ++i) {
        string duongDan = string("data/saoluu/") + tepCanCo[i];
        size_t viTri = duongDan.find(".dat");
        duongDan.insert(viTri, string("_") + ngayThang);
        ifstream tep(duongDan.c_str(), ios::binary);
        assert(tep.good());
    }

    cout << "[PASS] Sao luu du lieu theo ngay. " << loi << "\n";
    return 0;
}
