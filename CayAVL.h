
#pragma once
#include<iostream>
#include<string>
#include"SinhVien.h"

// ============================================================================
// File: CayAVL.h
// Muc dich:
//   - Dinh nghia nut va cac thao tac tren cay tim kiem nhi phan tu can bang AVL,
//     khoa sap xep/tim kiem la ma so sinh vien (`mssv`).
//   - Ly do chon cay AVL:
//     + Dam bao chieu cao cay luon O(log n) sau moi lan chen/xoa, tranh suy bien
//       thanh danh sach/cay lech O(n) khi them sinh vien theo thu tu tang/giam dan.
//     + Ho tro tim kiem theo `mssv` nhanh O(log n) va duyet trung thu tu (inorder)
//       tra ve danh sach sinh vien da sap xep tang dan theo `mssv`.
//     + Moi nut chi giu con tro `SinhVien*` de chia se cung mot ban ghi voi cac
//       cau truc khac ma khong nhan ban du lieu.
// ============================================================================
using namespace std;

// Mot nut trong cay AVL luu con tro toi SinhVien va chieu cao hien tai cua nut
struct NutAVL {
	SinhVien* sv = nullptr;  // Con tro toi ban ghi sinh vien
	NutAVL* trai = nullptr;  // Nhanh con trai (chua `mssv` nho hon nut hien tai)
	NutAVL* phai = nullptr;  // Nhanh con phai (chua `mssv` lon hon nut hien tai)
	int chieuCao = 1;        // Chieu cao nut (nut la mac dinh bang 1)
};
// Cap phat va khoi tao nut AVL moi chua con tro sinh vien
NutAVL* taoNutAVL(SinhVien* sv);

// Lay chieu cao an toan cua nut (nut rong tra ve 0)
int chieuCaoAVL(const NutAVL* nut);

// Tinh he so can bang = chieuCao(trai) - chieuCao(phai); hop le khi nam trong [-1, 1]
int canBangAVL(const NutAVL* nut);

// Cap nhat lai chieu cao nut sau khi thay doi lien ket con hoac xoay cay
void capNhatChieuCaoNut(NutAVL* nut);

// Xoay don phai de can bang khi lech trai (truong hop LL)
NutAVL* xoayPhaiAVL(NutAVL* nut);

// Xoay don trai de can bang khi lech phai (truong hop RR)
NutAVL* xoayTraiAVL(NutAVL* nut);

// Chen con tro sinh vien theo `mssv` va tu dong xoay can bang (LL, RR, LR, RL)
NutAVL* themAVL(NutAVL* goc, SinhVien* sv);

// Tim nut co `mssv` nho nhat trong cay con (dung khi xoa nut co 2 con)
NutAVL* timNutNhoNhat(NutAVL* goc);

// Xoa nut co `mssv` chi dinh va can bang lai cay AVL tu duoi len
NutAVL* xoaAVL(NutAVL* goc, const string& mssv);

// Tim nut chua sinh vien theo `mssv` trong O(log n); tra ve nullptr neu khong thay
NutAVL* timAVL(const NutAVL* goc, const string& mssv);

// Duyet trung thu tu (inorder) de in danh sach sinh vien tang dan theo `mssv`
void inThuTuAVL(const NutAVL* goc);

// Giai phong toan bo cac nut `NutAVL` (khong `delete` `sv` vi doi tuong thuoc ve noi quan ly chinh)
void giaiPhongAVL(NutAVL* goc);

// Thu thap con tro `SinhVien*` theo thu tu `mssv` tang dan vao mang `ds`
void layTatCaSinhVienAVL(const NutAVL* goc, SinhVien* ds[], int& soLuong);

