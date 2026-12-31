# Định dạng dữ liệu thư viện

`DuLieu/DuLieuMau.txt` chứa dữ liệu mẫu. Khi chạy lần đầu, chương trình dùng mẫu này để tạo `DuLieu/ThuVien.txt`. Hai file có cùng định dạng.

## Thứ tự các dòng

Mỗi dòng ghi một số đếm hoặc một bản ghi. Các trường trong bản ghi cách nhau bằng dấu `|`. Dữ liệu văn bản viết không dấu.

1. Dòng đầu ghi mã thẻ lớn nhất từng cấp. Mốc này vẫn được giữ khi xóa thẻ.
2. Dòng thứ hai ghi số đầu sách. Mỗi đầu sách có một dòng thông tin, theo sau là đúng số dòng cuốn sách đã ghi ở trường cuối.
3. Sau cuốn cuối cùng là một dòng ghi tổng số độc giả. Mỗi độc giả có một dòng thông tin, theo sau là đúng số dòng lịch sử mượn trả đã ghi ở trường cuối. Nếu số lượt bằng 0 thì chuyển ngay sang độc giả tiếp theo.

## Các trường theo thứ tự

**Đầu sách và từng cuốn thuộc đầu sách**

```text
ISBN|Ten sach|So trang|Tac gia|Nam xuat ban|The loai|So cuon
Ma cuon|Trang thai cuon|Vi tri
```

ISBN gồm 13 chữ số. Mã cuốn có dạng `ISBN#N`, trong đó N bắt đầu từ 1. Vị trí `A-01-02` nghĩa là khu A, kệ 01, tầng 02.

**Độc giả và từng lượt mượn của độc giả**

```text
Ma the|Ho va ten lot|Ten|Phai|Trang thai the|So luot muon
Ma cuon|Ngay muon|Ngay tra|Trang thai luot muon
```

Phái nhận `Nam` hoặc `Nu`. Ngày ghi theo dạng `dd/mm/yyyy`. Lượt đang mượn ghi `0/0/0` ở ô ngày trả. Khi báo mất, chương trình ghi ngày báo mất vào ô này.

| Trạng thái | 0 | 1 | 2 |
|---|---|---|---|
| Cuốn sách | Có thể cho mượn | Đang được mượn | Đã thanh lý |
| Thẻ độc giả | Bị khóa | Đang hoạt động | — |
| Lượt mượn | Đang mượn | Đã trả | Làm mất |

## Ví dụ một file hoàn chỉnh

```text
12
1
9786040000001|Cau truc du lieu|320|Tac gia Mau A|2024|Tin hoc|2
9786040000001#1|1|A-01-01
9786040000001#2|0|A-01-02
1
12|Nguyen Van|An|Nam|1|2
9786040000001#1|01/09/2026|05/09/2026|1
9786040000001#1|03/10/2026|0/0/0|0
```

Thư viện có một đầu sách với hai cuốn và một độc giả. An đã trả cuốn `#1` ngày 05/09 rồi mượn lại ngày 03/10. Vì thế, cuốn `#1` có trạng thái `1` và lượt mượn mới nhất có trạng thái `0`. Cuốn `#2` vẫn có thể cho mượn.
