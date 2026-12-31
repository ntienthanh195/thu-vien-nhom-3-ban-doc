#include "00_KhaiBaoChung.h"
#include <iostream>

// Liet ke sach dang muon cua mot doc gia.
void LietKeSachDangMuon(NutDocGia &docgia,
                       DanhSachDauSach &dsDauSach, ostream &out)
{
    MuonTra* q = docgia.thongTin.dsMuonTra;

    while (q != nullptr)
    {
        if (q->trangThai == MUON_DANG_MUON)
        {
            DauSach* d = nullptr;
            CuonSach* cuon = TimCuonSachToanCuc(dsDauSach, q->maSach, d);

            if (cuon != nullptr)
            {
                out << q->maSach << " - " << d->tenSach << endl;
            }
            else
            {
                out << q->maSach << " - Khong tim thay ten sach" << endl;
            }
        }

        q = q->next;
    }
}
