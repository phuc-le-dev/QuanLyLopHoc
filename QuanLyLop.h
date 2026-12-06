#pragma once
#include <iostream>
#include <string>
#include "MangDong.h"
#include "CayAVL.h"
#include "CayOS.h"
using namespace std;
// ============================================================================
// File: QuanLyLop.h
// Muc dich:
//   - Dinh nghia cau truc `QuanLyLop` dong vai tro lop dieu phoi trung tam,
//     ket hop nhieu cau truc du lieu de moi cau truc phat huy dung the manh:
//     + `dsSinhVien` (`MangDong`): so huu vung nho cac `SinhVien*` va duyet
//       theo chi so nhanh khi in danh sach hoac nap bang UI.
//     + `gocAVL` (`CayAVL`): sap xep theo `mssv` de kiem tra trung ma va tim
//       kiem sinh vien trong O(log n) thay vi duyet tuyen tinh mang.
//     + `cayXepHang` (`CayOS`): Order-Statistic Tree sap xep theo thu hang
//       (`dungTruoc`) de ho tro Rank / Select / Top K.
//   - Nguyen tac nhat quan du lieu: moi khi them, xoa, diem danh hoac sua
//     diem, `QuanLyLop` dong bo ca ba cau truc de tranh lech du lieu.
// ============================================================================
struct QuanLyLop {
	MangDong dsSinhVien;      // mang dong: so huu bo nho cac sinh vien
	NutAVL* gocAVL = nullptr; // cay AVL theo MSSV: ho tro tim kiem/kiem tra trung O(log n)
	CayOS cayXepHang;         // Cay OS theo thu hang: ho tro truy van thu hang va Top K
	int soBuoi = 0;           // Tong so buoi hoc chuan cua lop
};

// Khoi tao trang thai rong cho lop hoc va chuan hoa `soBuoi >= 0
void khoiTaoQuanLyLop(QuanLyLop& lop, int soBuoi);

// Them sinh vien vao lop: kiem tra trung MSSV, luu mang dong, dua vao AVL,
// khoi tao lich su buoi hoc mac dinh la vang, cap nhat thong ke va chen CayOS
bool themSVVaoLop(QuanLyLop& lop, SinhVien* sv);

// Xoa sinh vien khoi lop theo dung thu tu an toan: CayOS -> CayAVL -> MangDong (delete sv)
bool xoaSVKhoiLop(QuanLyLop& lop, const string& mssv);

// Tim con tro sinh vien theo `mssv` qua cay AVL trong O(log n)
SinhVien* timSVTrongLop(const QuanLyLop& lop, const string& mssv);

// Cap nhat diem danh 1 buoi cho sinh vien va duy tri thu tu dung tren `cayXepHang`
bool diemDanhSVTrongLop(QuanLyLop& lop, const string& mssv, int buoi, bool coMat);

// Cap nhat diem GK/CK, tinh lai thong ke va chen lai vao `cayXepHang` theo diem moi
bool capNhatDiemSVTrongLop(QuanLyLop& lop, const string& mssv, double diemGK, double diemCK);

// Sap xep lai mang con tro `dsSinhVien.ds` theo thu tu xep hang `dungTruoc`
void sapXepXepHangLop(QuanLyLop& lop);

// In danh sach sinh vien hien tai trong lop ra console
void inDanhSachLop(const QuanLyLop& lop);

// In danh sach sinh vien theo thu tu duyet trung thu tu cua `cayXepHang`
void inCayXepHangLop(const QuanLyLop& lop);

// Giai phong sach bo nho: huy `CayOS` -> huy `CayAVL` -> giai phong `MangDong` (chu so huu `SinhVien*`)
void giaiPhongQuanLyLop(QuanLyLop& lop);


