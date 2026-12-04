#ifndef DOTHI_SACH_H
#define DOTHI_SACH_H

#include "cacstruct.h"
#include <cstddef>
#include <string>
#include <vector>

// Do thi vo huong: moi dinh la mot sach; canh noi hai sach cung the loai.
// Danh sach ke duoc tu xay dung bang vector cac dinh ke.
class DoThiSach {
private:
    std::vector<Sach> danhSachSach_;
    std::vector< std::vector<std::size_t> > danhSachKe_;
    std::size_t timViTriISBN(const std::string& isbn) const;
public:
    void xayDung(const std::vector<Sach>& danhSachSach);
    bool goiYBFS(const std::string& isbn, std::vector<Sach>& ketQua) const;
    bool goiYDFS(const std::string& isbn, std::vector<Sach>& ketQua) const;
    std::size_t soDinh() const;
    std::size_t soCanh() const;
};

#endif
