#include"SinhVien.h"
// Khoi tao sinh vien moi va goi capNhatThongKeSV de dam bao cac truong
// thong ke (`soBuoiCoMat`, `tongKet`) luon nhat quan ngay tu luc tao.
void khoiTaoSinhVien(SinhVien& sv, const string& ma, const string& ten, double gk, double ck) {
	sv.mssv = ma;
	sv.hoTen = ten;
	sv.diemGK = gk;
	sv.diemCK = ck;
	capNhatThongKeSV(sv);
}

// Them 1 buoi diem danh cho sinh vien.
// Chi goi capNhatThongKeSV khi `themBuoi` thanh cong de tranh tinh lai thua
// khi thao tac bi tu choi (vi du: trung buoi hoac buoi khong hop le).
bool diemDanhSV(SinhVien& sv, int buoi, bool coMat) {
	bool hopLe = themBuoi(sv.lichSu, buoi, coMat);
	if (hopLe) {
		capNhatThongKeSV(sv);
	}
	return hopLe;
}

// Sua trang thai diem danh cua mot buoi da ton tai.
// Sau khi cap nhat buoi thanh cong, tinh lai diem chuyen can va tong ket
// vi ty le co mat cua sinh vien da thay doi.
bool suaDiemDanhSV(SinhVien& sv, int buoi, bool coMatMoi) {
	bool daCapNhat = capNhatBuoi(sv.lichSu, buoi, coMatMoi);
	if (daCapNhat) {
		capNhatThongKeSV(sv);
	}
	return daCapNhat;
}

// Quy doi ty le chuyen can (%) sang thang diem 10
double tinhDiemChuyenCan(const SinhVien& sv) {
	return tinhPhanTram(sv.lichSu) / 10.0;
}

// Cong thuc tinh diem tong ket cua mon hoc:
// Chuyen can (20%) + Giua ky (30%) + Cuoi ky (50%).
double tinhDiemTongKet(const SinhVien& sv) {
	double cc = tinhDiemChuyenCan(sv);
	return cc * 0.2 + sv.diemGK * 0.3 + sv.diemCK * 0.5;
}

// Ham dong bo trung tam: moi khi diem danh hoac diem thanh phan doi,
// can cap nhat lai ca `soBuoiCoMat` va `tongKet` de cac module khac
// (nhu bang diem, xep hang, xuat du lieu) doc duoc so lieu moi nhat. 
void capNhatThongKeSV(SinhVien& sv) {
	sv.soBuoiCoMat = demSoCoMat(sv.lichSu);
	sv.tongKet = tinhDiemTongKet(sv);
}

// Xep loai hoc luc theo diem tong ket
string xepLoaiHocLuc(const SinhVien& sv) {
	if (sv.tongKet >= 8.5) {
		return "Gioi";
	}
	if (sv.tongKet >= 7.0) {
		return "Kha";
	}
	if (sv.tongKet >= 5.5) {
		return "Trung binh";
	}
	if (sv.tongKet >= 4.0) {
		return "Yeu";
	}
	return "Kem";
}

// Tieu chi xep hang:
// Diem tong ket cao hon xep truoc. Xep theo MSSV tang dan
bool dungTruoc(const SinhVien* a, const SinhVien* b) {
	int tongKetA = (int)(a->tongKet * 100 + 0.5);
	int tongKetB = (int)(b->tongKet * 100 + 0.5);
	if (tongKetA != tongKetB) {
		return tongKetA > tongKetB;
	}
	return a->mssv < b->mssv;
}
// Don dep du lieu khi huy/xoa sinh vien: giai phong cac nut trong danh sach
// lien ket diem danh de tranh ro ri bo nho (memory leak) va dua thong ke ve 0.
void xoaDuLieuSV(SinhVien& sv) {
	xoaTatCa(sv.lichSu);
	sv.soBuoiCoMat = 0;
	sv.tongKet = 0;
}