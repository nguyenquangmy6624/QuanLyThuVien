# Huong dan doc code Tuan 8 - Cay Do-Den

Tai lieu nay giai thich Cay Do-Den theo cach trinh bay danh cho sinh vien CNTT nam 2-3.

## 1. Vi sao chon Cay Do-Den?

Trong danh sach goi y cua de bai co Cay Do-Den (Red-Black Tree). Day la mot loai Tree, khong phai Trie.

AVL van la cau truc bat buoc de quan ly sach theo ISBN trong phan CTDL. Cay Do-Den duoc bo sung nhu mot cay thu nghiem de tu cai dat, demo va so sanh voi AVL.

## 2. Doc cau truc nut

Mo `include/cay_do_den.h`:

```cpp
struct NutDoDen {
    Sach duLieu;
    bool mauDo;
    NutDoDen* trai;
    NutDoDen* phai;
    NutDoDen* cha;
};
```

- `duLieu`: thong tin cuon sach.
- `mauDo`: `true` la Do, `false` la Den.
- `trai`, `phai`: hai nut con.
- `cha`: nut cha, de quay cay va sua lien ket sau khi chen/xoa.

## 3. Hai phep quay

Mo `src/cay_do_den.cpp` va tim hai ham `quayTrai()` va `quayPhai()`.

- Quay trai: nut con phai di len, nut hien tai di xuong ben trai.
- Quay phai: nut con trai di len, nut hien tai di xuong ben phai.

Khi quay, phai cap nhat ca con tro con va con tro `cha`. Neu nut dang quay la goc thi phai cap nhat `goc`.

## 4. Them mot sach

Ham `them()` thuc hien theo cac buoc:

1. Cap phat mot nut moi, gan sach vao nut va mac dinh nut co mau Do.
2. Di tu goc xuong nhu cay tim kiem nhi phan: ISBN nho hon thi sang trai, lon hon thi sang phai.
3. Neu ISBN da ton tai thi huy nut vua cap phat va tra ve `false`.
4. Gan nut moi vao vi tri tim duoc va gan con tro cha.
5. Goi `canBangSauKhiThem()` de doi mau va quay cay neu can.
6. Gan mau goc ve Den.

## 5. Xoa mot sach

Ham `xoa()`:

1. Tim nut co ISBN can xoa. Neu khong co thi tra ve `false`.
2. Neu nut co 0 hoac 1 con, noi nut cha voi nut con con lai.
3. Neu nut co 2 con, tim nut nho nhat o nhanh phai de thay the.
4. Ghi nho mau cua nut bi tach khoi cay. Neu nut do co mau Den thi goi `canBangSauKhiXoa()`.
5. Giam so luong nut va dam bao goc co mau Den.

Trong ham sua sau khi xoa, `nut NULL` duoc xem la nut Den. Vi NULL khong co con tro cha nen ham nhan them `chaNut` va vi tri con de biet nhanh dang duoc sua.

## 6. Tim kiem va duyet

Tim kiem giong BST:

- ISBN bang nut hien tai: tim thay.
- ISBN nho hon: di sang trai.
- ISBN lon hon: di sang phai.

Duyet In-order theo thu tu `trai -> goc -> phai`, nen danh sach thu duoc tang dan theo ISBN.

## 7. Cac quy tac can nho

1. Moi nut co mau Do hoac Den.
2. Goc luon Den.
3. Nut NULL duoc xem la Den.
4. Nut Do khong duoc co con Do.
5. Moi duong tu mot nut den cac nut NULL phai co cung so nut Den.

Cac quy tac nay giup chieu cao cay khong vuot qua mot hang so ty le voi log2(n), vi vay tim/chen/xoa la O(log n) trong truong hop xau nhat.

## 8. So sanh nhanh voi AVL

- AVL can bang chat hon, nen co the tot khi can tim kiem nhieu.
- Red-Black Tree can bang long hon, nhung van dam bao O(log n) cho tim, them va xoa.
- Ca hai deu la cay tim kiem nhi phan tu can bang.

## 9. Chay demo

1. Chay `build.bat`.
2. Dang nhap.
3. Chon `12. Demo CTDL tu tim hieu: Cay Do-Den`.
4. Chon `1` de in danh sach; `2` de tim ISBN; `3` de them sach demo; `4` de xoa sach demo; `5` de so sanh voi AVL; `6` de kiem tra tinh chat cay.

Sach duoc them/xoa trong menu demo chi nam trong cay tam thoi, khong thay doi `data/sach.dat`.

## 10. Cau hoi giao vien co the hoi

**Hoi: Cay Do-Den khac AVL o dau?**

Tra loi: Ca hai la cay tim kiem nhi phan tu can bang. AVL can bang dua vao chenh lech chieu cao; Cay Do-Den can bang dua vao mau nut va so nut Den tren cac duong di. AVL can bang chat hon, con Cay Do-Den linh hoat hon khi them/xoa.

**Hoi: Tai sao nut moi ban dau co mau Do?**

Tra loi: Neu gan nut moi mau Do thi khong lam tang so nut Den tren duong di ngay. Sau do chi can sua cac vi pham mau Do-Do neu xuat hien.

**Hoi: Tai sao goc phai mau Den?**

Tra loi: Day la mot trong cac quy tac cua Cay Do-Den, giup duy tri tinh chat va so nut Den tren cac duong di.

**Hoi: Do phuc tap cua tim/chen/xoa la bao nhieu?**

Tra loi: O(log n) trong truong hop xau nhat vi chieu cao cay duoc gioi han O(log n).

**Hoi: Vi sao van giu AVL?**

Tra loi: Phan cau truc du lieu bat buoc cua de bai yeu cau AVL quan ly sach. Cay Do-Den la CTDL tu tim hieu them, duoc dung de demo va so sanh, khong thay the phan bat buoc.
