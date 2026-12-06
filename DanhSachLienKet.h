#pragma once
#include<iostream>
using namespace std;
// ============================================================================
// File: DanhSachLienKet.h
// (ho tro thuc the SinhVien)
// Muc dich:
//   - Dinh nghia cau truc danh sach lien ket don luu lich su diem danh theo
//     tung buoi hoc cua moi sinh vien.
//   - Ly do chon danh sach lien ket: so buoi hoc cua sinh vien tang dan theo
//     thoi gian, khong co dinh truoc; danh sach lien ket cap phat dong tung
//     nut (`BuoiDiemDanh`) linh hoat va giu con tro `cuoi` de chen cuoi O(1).
// ============================================================================

// Mot nut dai dien cho trang thai diem danh cua 1 buoi hoc
struct BuoiDiemDanh {
	int buoi;    // So thu tu buoi hoc (vi du: buoi 1, buoi 2, ...)
	bool coMat;  // true = co mat, false = vang mat
	BuoiDiemDanh* next;  // Con tro toi buoi hoc tiep theo trong danh sach
};

// Quan ly danh sach cac buoi diem danh thong qua hai dau `dau` va `cuoi`
struct DanhSachLienKet {
	BuoiDiemDanh* dau = nullptr;  // Nut buoi hoc dau tien
	BuoiDiemDanh* cuoi = nullptr;  // Nut buoi hoc cuoi cung (giup them cuoi nhanh)
};

// Kiem tra xem so buoi hoc da ton tai trong danh sach chua (tranh diem danh trung)
bool daCoBuoi(const DanhSachLienKet& ds, int buoi);

// Them mot buoi diem danh moi vao cuoi danh sach neu chua bi trung so buoi
bool themBuoi(DanhSachLienKet& ds, int buoi, bool coMat);

// Cap nhat trang thai co mat/vang cho mot buoi da co san trong danh sach
bool capNhatBuoi(DanhSachLienKet& ds, int buoi, bool coMatMoi);

// Dem tong so buoi da ghi nhan trong danh sach
int demTongBuoi(const DanhSachLienKet& ds);

// Dem so buoi sinh vien co mat (`coMat == true`)
int demSoCoMat(const DanhSachLienKet& ds);

// Tinh so buoi vang dua tren hieu giua tong so buoi va so buoi co mat
int soBuoiVang(const DanhSachLienKet& ds);

// Tinh ty le chuyen can theo phan tram (0.0 -> 100.0); tra ve 0.0 neu chua co buoi nao
double tinhPhanTram(const DanhSachLienKet& ds);

// Giai phong toan bo nut cap phat dong va reset `dau`, `cuoi` ve nullptr
void xoaTatCa(DanhSachLienKet& ds);

