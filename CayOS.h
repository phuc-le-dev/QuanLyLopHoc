#pragma once
#include<iostream>
#include<string>
#include"SinhVien.h"
using namespace std;
// ============================================================================
// File: CayOS.h
// Muc dich:
//   - Dinh nghia Order-Statistic Tree (cay AVL mo rong truong `soLuongNut`)
//     sap xep sinh vien theo thu tu xep hang (`dungTruoc`: diem cao hon truoc,
//     bang diem xet `mssv` nho hon truoc).
//   - Ly do chon Order-Statistic Tree:
//     + Khac voi `CayAVL` sap xep theo `mssv` de tim kiem ma, `CayOS` sap xep
//       theo thu hang hoc tap de ho tro truy van `SELECT(k)` (lay nguoi dung
//       thu k) va `RANK(sv)` (lay thu hang cua sinh vien) trong O(log n) ma
//       khong can sap xep lai toan bo danh sach moi lan xem bang xep hang.
//     + Luu `soLuongNut` (kich thuoc cay con) o tung nut giup tinh nhanh vi tri
//       thu tu nho nhat phuc vu chuc nang Top K / xep hang.
// ============================================================================

// Mot nut trong Order-Statistic Tree luu con tro sinh vien, chieu cao va
// tong so nut thuoc cay con co goc la nut nay (`soLuongNut`)
struct NutOS {
	SinhVien* sv = nullptr;  // Con tro toi doi tuong SinhVien
	NutOS* trai = nullptr;   // Nhanh con trai (chua sinh vien xep hang tot hon / dung truoc)
	NutOS* phai = nullptr;   // Nhanh con phai (chua sinh vien xep hang sau)
	int ChieuCao = 1;        // Chieu cao nut phuc vu can bang AVL
	int soLuongNut = 1;      // Tong so nut trong cay con (ke ca nut hien tai)
};

// Cau truc bao quan ly goc cua Order-Statistic Tree
struct CayOS {
	NutOS* goc = nullptr;  // Con tro nut goc cua cay (nullptr khi cay rong)
};

// Lay chieu cao nut an toan (nut rong tra ve 0)
int layChieuCaoOS(const NutOS* nut);

// Lay so luong nut trong cay con an toan (nut rong tra ve 0)
int laySoLuongNutOS(const NutOS* nut);

// Cap nhat dong thoi `ChieuCao` va `soLuongNut` sau moi thay doi cau truc cay
void capNhatNutOS(NutOS* nut);

// Tinh he so can bang AVL = chieuCao(trai) - chieuCao(phai)
int canBangOS(const NutOS* nut);

// Xoay don phai can bang nut va cap nhat lai chieu cao + so luong nut
NutOS* xoayPhaiOS(NutOS* nut);

// Xoay don trai can bang nut va cap nhat lai chieu cao + so luong nut
NutOS* xoayTraiOS(NutOS* nut);

// Ham dung chung cap nhat thong tin nut va xoay can bang (LL, RR, LR, RL)
NutOS* canBangLaiOS(NutOS* goc);

// Chen de quy 1 sinh vien vao cay con theo thu tu `dungTruoc`; cap nhat co `daThem`
NutOS* themNutOS(NutOS* goc, SinhVien* sv, bool& daThem);

// Giao dien them sinh vien vao `CayOS` (chan con tro null va trung con tro `sv`)
void themSinhVienOS(CayOS& cay, SinhVien* sv);

// Tim nut co thu hang tot nhat (lech trai nhat) trong cay con
NutOS* timNutNhoNhatOS(NutOS* goc);

// Xoa de quy nut chua `sv` khoi cay con; luu y xoa TRUOC khi thay doi diem cua `sv`
NutOS* xoaNutOS(NutOS* goc, SinhVien* sv, bool& daXoa);

// Giao dien xoa sinh vien khoi `CayOS` va can bang lai cay
void xoaSinhVienOS(CayOS& cay, SinhVien* sv);

// SELECT(k): tra ve con tro sinh vien dung thu `viTriThuK` (tinh tu 1) trong O(log n)
SinhVien* laySinhVienThuK(const NutOS* goc, int viTriThuK);

// RANK(sv): tra ve thu hang (tinh tu 1) cua `sv` trong O(log n); tra ve -1 neu khong co
int layThuHangSV(const NutOS* goc, const SinhVien* sv);

// Lay toi da `K` sinh vien dung dau bang duyet trung thu tu va dung som khi du `K`
void layTopKOS(const NutOS* goc, int K, SinhVien* ketQua[], int& daLay);

// Duyet trung thu tu (inorder) de in danh sach sinh vien theo thu hang tang dan
void duyetTrungThuTuOS(const NutOS* goc);

// Giai phong de quy cac nut `NutOS` (khong huy `sv` de tranh giai phong trung lap)
void giaiPhongNutOS(NutOS* nut);

// Giai phong toan bo cay `CayOS` va dua `cay.goc` ve `nullptr`
void giaiPhongCayOS(CayOS& cay);
