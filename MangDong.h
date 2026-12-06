#pragma once
#include<iostream>
#include"SinhVien.h"
using namespace std;
// ============================================================================
// File: MangDong.h
// Muc dich:
//   - Dinh nghia cau truc mang dong luu danh sach con tro `SinhVien*`.
//   - Ly do chon mang dong chua con tro `SinhVien*`:
//     + Khong bi gioi han so luong sinh vien co dinh nhu mang tinh.
//     + Truy cap phan tu theo chi so `i` nhanh O(1) khi duyet hoac nap bang UI.
//     + Luu con tro `SinhVien*` giup cac cau truc khac (nhu cay xep hang hoac
//       quan ly lop) co the tham chieu toi cung mot ban ghi sinh vien ma khong
//       phai copy lai toan bo struct + danh sach lien ket diem danh.
// ============================================================================
struct MangDong {
	SinhVien** ds = nullptr;  // Mang dong cac con tro tro toi tung doi tuong SinhVien
	int soLuong = 0;  // So luong sinh vien hien co trong mang
	int sucChua = 0;  // Suc chua toi da hien tai cua mang truoc khi can cap phat lai
};

// Truy xuat an toan con tro SinhVien tai vi tri `viTri` (tra ve nullptr neu ngoai bien)
SinhVien* laySinhVienTai(const MangDong& md, int viTri);

// Cap phat mang moi voi `sucChuaMoi` lon hon hien tai, sao chep du lieu va giai phong mang cu
void moRongMangDong(MangDong& md, int sucChuaMoi);

// Them con tro sinh vien vao cuoi mang: chan con tro null, chan trung mssv, tu mo rong khi day
bool themSinhVien(MangDong& md, SinhVien* sv);

// Tim chi so cua sinh vien theo `mssv`; tra ve -1 neu khong tim thay
int timViTriTheoMSSV(const MangDong& md, const string& mssv);

// Xoa sinh vien theo `mssv`, don cac phan tu sau len va tuy chon giai phong vung nho
bool xoaSinhVienTheoMSSV(MangDong& md, const string& mssv, bool giaiPhongVungNho = true);

// Giai phong vung nho cua tung sinh vien va mang con tro `ds` khi ket thuc chuong trinh
void giaiPhongMangDong(MangDong& md);
