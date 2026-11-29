#pragma once
#include <iostream>
#include <string>
#include "MangDong.h"
#include "CayAVL.h"
#include "CayOS.h"
using namespace std;

struct QuanLyLop {
	MangDong dsSinhVien;      // mang dong: so huu bo nho cac sinh vien
	NutAVL* gocAVL = nullptr; // cay AVL theo MSSV: tim kiem O(log n)
	CayOS cayXepHang;         // cay OS theo diem: Rank / Select / Top K
	int soBuoi = 0;
};

void khoiTaoQuanLyLop(QuanLyLop& lop, int soBuoi);
bool themSVVaoLop(QuanLyLop& lop, SinhVien* sv);
bool xoaSVKhoiLop(QuanLyLop& lop, const string& mssv);
SinhVien* timSVTrongLop(const QuanLyLop& lop, const string& mssv);
bool diemDanhSVTrongLop(QuanLyLop& lop, const string& mssv, int buoi, bool coMat);
bool capNhatDiemSVTrongLop(QuanLyLop& lop, const string& mssv, double diemGK, double diemCK);
void sapXepXepHangLop(QuanLyLop& lop);
void inDanhSachLop(const QuanLyLop& lop);
void inCayXepHangLop(const QuanLyLop& lop);
void giaiPhongQuanLyLop(QuanLyLop& lop);
