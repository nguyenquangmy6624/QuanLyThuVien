#include "cay_do_den.h"

using namespace std;

// Chuc nang: Khoi tao cay Do-Den rong.
CayDoDen::CayDoDen() {
    goc = NULL;
    soLuong = 0;
}

CayDoDen::~CayDoDen() {
    xoaTatCa();
}

// Quay trai quanh nut. Nut con phai se len lam goc cua nhanh.
void CayDoDen::quayTrai(NutDoDen* nut) {
    if (nut == NULL || nut->phai == NULL) return;

    NutDoDen* nutMoi = nut->phai;
    nut->phai = nutMoi->trai;

    if (nutMoi->trai != NULL) {
        nutMoi->trai->cha = nut;
    }

    nutMoi->cha = nut->cha;
    if (nut->cha == NULL) {
        goc = nutMoi;
    } else if (nut == nut->cha->trai) {
        nut->cha->trai = nutMoi;
    } else {
        nut->cha->phai = nutMoi;
    }

    nutMoi->trai = nut;
    nut->cha = nutMoi;
}

// Quay phai quanh nut. Nut con trai se len lam goc cua nhanh.
void CayDoDen::quayPhai(NutDoDen* nut) {
    if (nut == NULL || nut->trai == NULL) return;

    NutDoDen* nutMoi = nut->trai;
    nut->trai = nutMoi->phai;

    if (nutMoi->phai != NULL) {
        nutMoi->phai->cha = nut;
    }

    nutMoi->cha = nut->cha;
    if (nut->cha == NULL) {
        goc = nutMoi;
    } else if (nut == nut->cha->phai) {
        nut->cha->phai = nutMoi;
    } else {
        nut->cha->trai = nutMoi;
    }

    nutMoi->phai = nut;
    nut->cha = nutMoi;
}

// Sua mau va xoay cay sau khi chen mot nut moi mau do.
void CayDoDen::canBangSauKhiThem(NutDoDen* nut) {
    while (nut != goc && nut->cha != NULL && nut->cha->mauDo == true) {
        NutDoDen* cha = nut->cha;
        NutDoDen* ong = cha->cha;

        if (ong == NULL) break;

        // Truong hop cha nam ben trai cua ong.
        if (cha == ong->trai) {
            NutDoDen* chu = ong->phai;

            // Truong hop 1: chu mau do, chi can doi mau.
            if (chu != NULL && chu->mauDo == true) {
                cha->mauDo = false;
                chu->mauDo = false;
                ong->mauDo = true;
                nut = ong;
            } else {
                // Truong hop 2: nut nam ben phai cua cha, quay trai tai cha.
                if (nut == cha->phai) {
                    nut = cha;
                    quayTrai(nut);
                    cha = nut->cha;
                    ong = cha->cha;
                }

                // Truong hop 3: doi mau va quay phai tai ong.
                cha->mauDo = false;
                ong->mauDo = true;
                quayPhai(ong);
            }
        } else {
            // Truong hop doi xung: cha nam ben phai cua ong.
            NutDoDen* chu = ong->trai;

            if (chu != NULL && chu->mauDo == true) {
                cha->mauDo = false;
                chu->mauDo = false;
                ong->mauDo = true;
                nut = ong;
            } else {
                if (nut == cha->trai) {
                    nut = cha;
                    quayPhai(nut);
                    cha = nut->cha;
                    ong = cha->cha;
                }

                cha->mauDo = false;
                ong->mauDo = true;
                quayTrai(ong);
            }
        }
    }

    // Goc cua cay do-den luon phai co mau den.
    if (goc != NULL) {
        goc->mauDo = false;
    }
}

// Tim nut co ISBN nho nhat trong mot nhanh cay.
NutDoDen* CayDoDen::timNutNhoNhat(NutDoDen* nut) const {
    while (nut != NULL && nut->trai != NULL) {
        nut = nut->trai;
    }
    return nut;
}

// Thay nut cu bang nut moi trong cay, dong thoi cap nhat con tro cha.
void CayDoDen::thayNut(NutDoDen* nutCu, NutDoDen* nutMoi) {
    if (nutCu->cha == NULL) {
        goc = nutMoi;
    } else if (nutCu == nutCu->cha->trai) {
        nutCu->cha->trai = nutMoi;
    } else {
        nutCu->cha->phai = nutMoi;
    }

    if (nutMoi != NULL) {
        nutMoi->cha = nutCu->cha;
    }
}

// Can bang lai sau khi xoa nut den. Nut NULL duoc xem la nut den.
void CayDoDen::canBangSauKhiXoa(NutDoDen* nut, NutDoDen* chaNut, bool nutLaConTrai) {
    while (nut != goc && (nut == NULL || nut->mauDo == false)) {
        if (chaNut == NULL) break;

        // Neu nut NULL thi dung vi tri con trai/con phai da luu truoc khi xoa.
        if (nut != NULL) nutLaConTrai = (nut == chaNut->trai);

        if (nutLaConTrai) {
            NutDoDen* anhEm = chaNut->phai;

            // Truong hop 1: anh em mau do.
            if (anhEm != NULL && anhEm->mauDo == true) {
                anhEm->mauDo = false;
                chaNut->mauDo = true;
                quayTrai(chaNut);
                anhEm = chaNut->phai;
            }

            // Truong hop 2: ca hai con cua anh em deu den.
            if (anhEm == NULL ||
                ((anhEm->trai == NULL || anhEm->trai->mauDo == false) &&
                 (anhEm->phai == NULL || anhEm->phai->mauDo == false))) {
                if (anhEm != NULL) anhEm->mauDo = true;
                nut = chaNut;
                chaNut = nut->cha;
                if (chaNut != NULL) nutLaConTrai = (nut == chaNut->trai);
            } else {
                // Truong hop 3: con phai den, con trai do.
                if (anhEm->phai == NULL || anhEm->phai->mauDo == false) {
                    if (anhEm->trai != NULL) anhEm->trai->mauDo = false;
                    anhEm->mauDo = true;
                    quayPhai(anhEm);
                    anhEm = chaNut->phai;
                }

                // Truong hop 4: doi mau va quay trai tai cha.
                if (anhEm != NULL) anhEm->mauDo = chaNut->mauDo;
                chaNut->mauDo = false;
                if (anhEm != NULL && anhEm->phai != NULL) anhEm->phai->mauDo = false;
                quayTrai(chaNut);
                nut = goc;
                chaNut = NULL;
            }
        } else {
            // Cac truong hop doi xung khi nut nam ben phai.
            NutDoDen* anhEm = chaNut->trai;

            if (anhEm != NULL && anhEm->mauDo == true) {
                anhEm->mauDo = false;
                chaNut->mauDo = true;
                quayPhai(chaNut);
                anhEm = chaNut->trai;
            }

            if (anhEm == NULL ||
                ((anhEm->trai == NULL || anhEm->trai->mauDo == false) &&
                 (anhEm->phai == NULL || anhEm->phai->mauDo == false))) {
                if (anhEm != NULL) anhEm->mauDo = true;
                nut = chaNut;
                chaNut = nut->cha;
                if (chaNut != NULL) nutLaConTrai = (nut == chaNut->trai);
            } else {
                if (anhEm->trai == NULL || anhEm->trai->mauDo == false) {
                    if (anhEm->phai != NULL) anhEm->phai->mauDo = false;
                    anhEm->mauDo = true;
                    quayTrai(anhEm);
                    anhEm = chaNut->trai;
                }

                if (anhEm != NULL) anhEm->mauDo = chaNut->mauDo;
                chaNut->mauDo = false;
                if (anhEm != NULL && anhEm->trai != NULL) anhEm->trai->mauDo = false;
                quayPhai(chaNut);
                nut = goc;
                chaNut = NULL;
            }
        }
    }

    if (nut != NULL) nut->mauDo = false;
}

// Tim nut theo ISBN, giong cach tim tren cay BST.
NutDoDen* CayDoDen::timNut(const string& isbn) const {
    NutDoDen* hienTai = goc;

    while (hienTai != NULL) {
        if (isbn == hienTai->duLieu.isbn) {
            return hienTai;
        }

        if (isbn < hienTai->duLieu.isbn) {
            hienTai = hienTai->trai;
        } else {
            hienTai = hienTai->phai;
        }
    }

    return NULL;
}

// Duyet In-order de lay sach theo ISBN tang dan.
void CayDoDen::duyetInOrder(NutDoDen* nut, vector<Sach>& ketQua) const {
    if (nut == NULL) return;

    duyetInOrder(nut->trai, ketQua);
    ketQua.push_back(nut->duLieu);
    duyetInOrder(nut->phai, ketQua);
}

// Giai phong toan bo nut da cap phat.
void CayDoDen::giaiPhong(NutDoDen* nut) {
    if (nut == NULL) return;

    giaiPhong(nut->trai);
    giaiPhong(nut->phai);
    delete nut;
}

// Tra ve so nut den tren moi nhanh; -1 neu phat hien vi pham mau.
int CayDoDen::kiemTraMau(NutDoDen* nut, bool& hopLe) const {
    if (nut == NULL) return 1; // Nut NULL duoc xem nhu nut den.

    // Nut do khong duoc co con do.
    if (nut->mauDo == true) {
        if ((nut->trai != NULL && nut->trai->mauDo == true) ||
            (nut->phai != NULL && nut->phai->mauDo == true)) {
            hopLe = false;
            return -1;
        }
    }

    int denTrai = kiemTraMau(nut->trai, hopLe);
    int denPhai = kiemTraMau(nut->phai, hopLe);

    if (!hopLe || denTrai != denPhai) {
        hopLe = false;
        return -1;
    }

    if (nut->mauDo == false) return denTrai + 1;
    return denTrai;
}

// Them sach theo ISBN. Neu ISBN trung thi khong chen.
bool CayDoDen::them(const Sach& sach) {
    NutDoDen* nutMoi = new NutDoDen;
    nutMoi->duLieu = sach;
    nutMoi->mauDo = true;
    nutMoi->trai = NULL;
    nutMoi->phai = NULL;
    nutMoi->cha = NULL;

    if (goc == NULL) {
        nutMoi->mauDo = false;
        goc = nutMoi;
        soLuong++;
        return true;
    }

    NutDoDen* cha = NULL;
    NutDoDen* hienTai = goc;

    while (hienTai != NULL) {
        cha = hienTai;
        if (sach.isbn < hienTai->duLieu.isbn) {
            hienTai = hienTai->trai;
        } else if (sach.isbn > hienTai->duLieu.isbn) {
            hienTai = hienTai->phai;
        } else {
            delete nutMoi;
            return false;
        }
    }

    nutMoi->cha = cha;
    if (sach.isbn < cha->duLieu.isbn) {
        cha->trai = nutMoi;
    } else {
        cha->phai = nutMoi;
    }

    soLuong++;
    canBangSauKhiThem(nutMoi);
    return true;
}

// Chuc nang: Tim sach theo ISBN trong cay Do-Den.
const Sach* CayDoDen::timKiem(const string& isbn) const {
    NutDoDen* nut = timNut(isbn);
    if (nut == NULL) return NULL;
    return &nut->duLieu;
}

// Xoa sach theo ISBN va can bang lai neu nut bi xoa co mau den.
bool CayDoDen::xoa(const string& isbn) {
    NutDoDen* nutCanXoa = timNut(isbn);
    if (nutCanXoa == NULL) return false;

    NutDoDen* nutThayThe = nutCanXoa;
    bool mauBanDau = nutThayThe->mauDo;
    NutDoDen* nutCon = NULL;
    NutDoDen* chaCuaNutCon = NULL;
    bool nutConLaConTrai = false;

    if (nutCanXoa->trai == NULL) {
        nutCon = nutCanXoa->phai;
        chaCuaNutCon = nutCanXoa->cha;
        nutConLaConTrai = (nutCanXoa->cha != NULL && nutCanXoa == nutCanXoa->cha->trai);
        thayNut(nutCanXoa, nutCanXoa->phai);
        if (nutCon != NULL) chaCuaNutCon = nutCon->cha;
    } else if (nutCanXoa->phai == NULL) {
        nutCon = nutCanXoa->trai;
        chaCuaNutCon = nutCanXoa->cha;
        nutConLaConTrai = (nutCanXoa->cha != NULL && nutCanXoa == nutCanXoa->cha->trai);
        thayNut(nutCanXoa, nutCanXoa->trai);
        if (nutCon != NULL) chaCuaNutCon = nutCon->cha;
    } else {
        nutThayThe = timNutNhoNhat(nutCanXoa->phai);
        mauBanDau = nutThayThe->mauDo;
        nutCon = nutThayThe->phai;

        if (nutThayThe->cha == nutCanXoa) {
            chaCuaNutCon = nutThayThe;
            nutConLaConTrai = false; // Nut thay the la cha cua nut con ben phai.
            if (nutCon != NULL) nutCon->cha = nutThayThe;
        } else {
            chaCuaNutCon = nutThayThe->cha;
            nutConLaConTrai = (nutThayThe == nutThayThe->cha->trai);
            thayNut(nutThayThe, nutThayThe->phai);
            nutThayThe->phai = nutCanXoa->phai;
            nutThayThe->phai->cha = nutThayThe;
        }

        thayNut(nutCanXoa, nutThayThe);
        nutThayThe->trai = nutCanXoa->trai;
        nutThayThe->trai->cha = nutThayThe;
        nutThayThe->mauDo = nutCanXoa->mauDo;
    }

    delete nutCanXoa;
    soLuong--;

    if (mauBanDau == false) {
        canBangSauKhiXoa(nutCon, chaCuaNutCon, nutConLaConTrai);
    }

    if (goc != NULL) goc->mauDo = false;
    return true;
}

// Chuc nang: Lay sach theo ISBN tang dan bang duyet In-order.
void CayDoDen::duyetTangDan(vector<Sach>& ketQua) const {
    ketQua.clear();
    duyetInOrder(goc, ketQua);
}

int CayDoDen::kichThuoc() const {
    return soLuong;
}

bool CayDoDen::kiemTraConTroCha(NutDoDen* nut, NutDoDen* cha) const {
    if (nut == NULL) return true;
    if (nut->cha != cha) return false;
    return kiemTraConTroCha(nut->trai, nut) && kiemTraConTroCha(nut->phai, nut);
}

// Chuc nang: Kiem tra thu tu ISBN, mau goc, mau cac node va so node Den tren cac nhanh.
bool CayDoDen::kiemTraCay() const {
    if (goc == NULL) return soLuong == 0;
    if (goc->cha != NULL || goc->mauDo == true) return false;
    if (!kiemTraConTroCha(goc, NULL)) return false;

    bool hopLe = true;
    kiemTraMau(goc, hopLe);
    if (!hopLe) return false;

    vector<Sach> danhSach;
    duyetTangDan(danhSach);
    if (static_cast<int>(danhSach.size()) != soLuong) return false;

    for (size_t i = 1; i < danhSach.size(); ++i) {
        if (danhSach[i - 1].isbn >= danhSach[i].isbn) return false;
    }

    return true;
}

void CayDoDen::xoaTatCa() {
    giaiPhong(goc);
    goc = NULL;
    soLuong = 0;
}
