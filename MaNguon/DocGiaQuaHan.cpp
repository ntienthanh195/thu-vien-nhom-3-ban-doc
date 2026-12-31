#include "00_KhaiBaoChung.h"

// Moi dong bao cao giu dia chi nut trong cay va so ngay da tinh.
struct DocGiaQuaHan
{
    const NutDocGia* docGia;
    long long soNgayQuaHan;
};

long long TinhSoNgayQuaHanLonNhat( const DocGia &docgia, const NgayThang &ngayKiemTra)
{
    MuonTra* q = docgia.dsMuonTra;
    long long ngayMuonLonNhat = 0;

    while (q != nullptr)
    {
        if (q->trangThai == MUON_DANG_MUON)
        {
            long long soNgayMuon =
                KhoangCachNgay(q->ngayMuon, ngayKiemTra);

            if (soNgayMuon > ngayMuonLonNhat)
            {
                ngayMuonLonNhat = soNgayMuon;
            }
        }

        q = q->next;
    }

    if (ngayMuonLonNhat < 7)
        return 0;

    return ngayMuonLonNhat - 7 + 1;
}

void ThuThapDocGiaQuaHan(const NutDocGia* root, DocGiaQuaHan ds[],
                        const NgayThang &ngayKiemTra, int &soLuong, int sucChua)
{
    if (root == nullptr || soLuong >= sucChua) return;

    ThuThapDocGiaQuaHan(root->left, ds, ngayKiemTra, soLuong, sucChua);
    if (soLuong >= sucChua) return;

    // Chi duyet lich su mot lan cho moi doc gia trong bao cao.
    long long soNgay = TinhSoNgayQuaHanLonNhat(root->thongTin, ngayKiemTra);
    if (soNgay > 0)
    {
        ds[soLuong].docGia = root;
        ds[soLuong].soNgayQuaHan = soNgay;
        soLuong++;
    }

    ThuThapDocGiaQuaHan(root->right, ds, ngayKiemTra, soLuong, sucChua);
}

// Merge Sort giam dan theo so ngay qua han.
static void SapXepDocGiaQuaHan(DocGiaQuaHan ds[], DocGiaQuaHan tam[],
                              int trai, int phai)
{
    if (trai >= phai) return;

    int giua = trai + (phai - trai) / 2;
    SapXepDocGiaQuaHan(ds, tam, trai, giua);
    SapXepDocGiaQuaHan(ds, tam, giua + 1, phai);

    // Tron hai nua, luon chep ca doc gia va so ngay di cung nhau.
    int i = trai;
    int j = giua + 1;
    int k = trai;
    while (i <= giua && j <= phai)
    {
        // Bang so ngay thi lay ben trai truoc de giu thu tu ma the tang dan.
        if (ds[i].soNgayQuaHan >= ds[j].soNgayQuaHan)
            tam[k++] = ds[i++];
        else
            tam[k++] = ds[j++];
    }

    while (i <= giua)
        tam[k++] = ds[i++];
    while (j <= phai)
        tam[k++] = ds[j++];

    for (int viTri = trai; viTri <= phai; viTri++)
        ds[viTri] = tam[viTri];
}

void InDanhSachDocGiaQuaHan(
    const CayDocGia &cay,
    const NgayThang &ngayKiemTra, ostream &out)
{
    if (!NgayHopLe(ngayKiemTra))
    {
        out << "Ngay kiem tra khong hop le.\n";
        return;
    }

    int sucChua = DemDocGia(cay);
    if (sucChua == 0)
    {
        out << "Danh sach doc gia rong.\n";
        return;
    }

    DocGiaQuaHan* ds = new DocGiaQuaHan[sucChua];
    int soLuong = 0;

    ThuThapDocGiaQuaHan(
        cay.root, ds, ngayKiemTra, soLuong, sucChua);

    if (soLuong == 0)
    {
        out << "Khong co doc gia muon sach qua han.\n";
    }
    else
    {
        if (soLuong > 1)
        {
            DocGiaQuaHan* tam = new DocGiaQuaHan[soLuong];
            SapXepDocGiaQuaHan(ds, tam, 0, soLuong - 1);
            delete[] tam;
        }

        out << "MA THE | HO TEN | SO NGAY QUA HAN\n";

        for (int i = 0; i < soLuong; i++)
        {
            const DocGia &dg = ds[i].docGia->thongTin;
            out << dg.maThe << " | " << dg.ho << " " << dg.ten << " | "
                << ds[i].soNgayQuaHan << '\n';
        }
    }

    delete[] ds;
}
