#pragma once
#include<string>
#include"DanhSachLienKet.h"
using namespace std;
// ============================================================================
// File: SinhVien.h
// Muc dich:
//   - Dinh nghia cau truc du lieu thuc the SinhVien va cac ham thao tac cot loi.
//   - Su dung DanhSachLienKet cho truong `lichSu` vi so buoi hoc co the tang
//     dan theo thoi gian va can them/cap nhat tung buoi linh hoat.
//   - Luu san `soBuoiCoMat` va `tongKet` de phuc vu truy van thong ke/xep hang
//     nhanh ma khong phai tinh lai lien tuc khi chi doc ket qua.
// ============================================================================
struct SinhVien {
	string mssv;       // Khoa dinh danh duy nhat 
	string hoTen;      // ho va ten sinh vien
	double diemGK = 0; // diem gia ky (thang 10)
	double diemCK = 0; //diem cuoi ky (thang 10)
	int soBuoiCoMat = 0; // so buoi co mat, dong bo tu 'lichSu';
	double tongKet = 0; // diem tong ket dung de xep hang (ranking)
	DanhSachLienKet lichSu; //Danh Sach Lien Ket luu lich lich su diem danh tung buoi 
};
// Gan thong tin ban dau va cap nhat thong ke cho sinh vien
void khoiTaoSinhVien(SinhVien& sv, const string& ma, const string& ten, double gk, double ck);

// Ghi nhan 1 buoi diem danh moi , tra ve false neu buoi bi trung/khong hop le
bool diemDanhSV(SinhVien& sv, int buoi, bool coMat);

// cap nhat trang thai co mat/vang cho 1 buoi da co trong lich su diem danh
bool suaDiemDanhSV(SinhVien& sv, int buoi, bool coMatMoi);

// Quy doi ty le chuyen can(%) sang thang diem 10
double tinhDiemChuyenCan(const SinhVien& sv);

// Tinh diem tong ket dua tren chuyen can (20%), giua ky (30%), cuoi ky (50%)
double tinhDiemTongKet(const SinhVien& sv);

// Dong bo 'soBuoiCoMat' va  'tongKet' sau khi du lieu diem danh hoawc diem thanh phan thay doi 
void capNhatThongKeSV(SinhVien& sv);

// Xep loai hoc luc theo diem tong ket
string xepLoaiHocLuc(const SinhVien& sv);

// So sanh xep hang: tong ket cao hon dung truoc, bang diem thi mssv nho hon dung truoc
bool dungTruoc(const SinhVien* a, const SinhVien* b);

// Giai phong bo nho danh sach lien ket diem danh va reset he thong ve trang thai ban dau 
void xoaDuLieuSV(SinhVien& sv);