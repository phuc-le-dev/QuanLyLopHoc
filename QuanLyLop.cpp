#include "QuanLyLop.h"

// Khoi tao cac truong cua `QuanLyLop` ve trang thai sach truoc khi su dung.
// Chan `soBuoi < 0` bang 0 de tranh so buoi hoc am.
void khoiTaoQuanLyLop(QuanLyLop& lop, int soBuoi) {
	lop.dsSinhVien.ds = nullptr;
	lop.dsSinhVien.soLuong = 0;
	lop.dsSinhVien.sucChua = 0;
	lop.gocAVL = nullptr;
	lop.cayXepHang.goc = nullptr;
	lop.soBuoi = (soBuoi < 0) ? 0 : soBuoi;
}

// Them sinh vien moi vao lop theo dung thu tu de giu 3 cau truc nhat quan:
// 1. Kiem tra `sv != nullptr` va khong trung `mssv` tren `gocAVL` (O(log n)).
// 2. Them con tro `sv` vao `dsSinhVien` (`MangDong`) de noi quan ly chinh giu.
// 3. Chen `sv` vao `gocAVL` (khoa `mssv`).
// 4. Khoi tao cac buoi hoc `1..lop.soBuoi` voi trang thai mac dinh la vang (`false`)
//    cho sinh vien moi, sau do goi `capNhatThongKeSV` de tinh diem chuyen can/tong ket.
// 5. Dua `sv` vao `cayXepHang` (`CayOS`) SAU khi diem/thong ke da duoc tinh xong
//    de vi tri nut trong cay xep hang phan anh dung thu hang hien tai.
bool themSVVaoLop(QuanLyLop& lop, SinhVien* sv) {
	if (sv == nullptr) {
		return false;
	}
	if (timAVL(lop.gocAVL, sv->mssv) != nullptr) {   // trung MSSV (kiem tra bang AVL, O(log n))
		return false;
	}
	if (!themSinhVien(lop.dsSinhVien, sv)) {
		return false;
	}
	lop.gocAVL = themAVL(lop.gocAVL, sv);
	for (int b = 1; b <= lop.soBuoi; b++) {
		themBuoi(sv->lichSu, b, false);   // buoi da co thi bo qua
	}
	capNhatThongKeSV(*sv);
	themSinhVienOS(lop.cayXepHang, sv);
	return true;
}

// Xoa sinh vien khoi lop theo thu tu nguoc voi luc tao tham chieu:
// 1. Go khoi `cayXepHang` (`CayOS`).
// 2. Xoa nut khoi `gocAVL` (`CayAVL`).
// 3. Xoa khoi `dsSinhVien` (`MangDong`) voi `giaiPhongVungNho = true` de huy
//    `lichSu` va `delete sv` tai dung noi so huu chinh.
bool xoaSVKhoiLop(QuanLyLop& lop, const string& mssv) {
	SinhVien* sv = timSVTrongLop(lop, mssv);
	if (sv == nullptr) {
		return false;
	}
	xoaSinhVienOS(lop.cayXepHang, sv);     // 1. xoa khoi cay xep hang
	lop.gocAVL = xoaAVL(lop.gocAVL, mssv); // 2. xoa khoi cay AVL
	return xoaSinhVienTheoMSSV(lop.dsSinhVien, mssv, true);   // 3. xoa khoi mang + delete sv
}

// Tra cuu nhanh con tro `SinhVien*` theo `mssv` thong qua cay AVL (O(log n)).
SinhVien* timSVTrongLop(const QuanLyLop& lop, const string& mssv) {
	NutAVL* nut = timAVL(lop.gocAVL, mssv);   // tim bang AVL, O(log n)
	if (nut == nullptr) {
		return nullptr;
	}
	return nut->sv;
}

// Cap nhat trang thai diem danh cua 1 buoi hoc:
// Vi `CayOS` sap xep theo thu hang (co lien quan den diem chuyen can -> tong ket),
// can xoa nut cu khoi `cayXepHang` TRUOC khi sua buoi va chen lai SAU khi
// `suaDiemDanhSV` da cap nhat `tongKet` moi, giup cay luon dung thu tu BST.
bool diemDanhSVTrongLop(QuanLyLop& lop, const string& mssv, int buoi, bool coMat) {
	SinhVien* sv = timSVTrongLop(lop, mssv);
	if (sv == nullptr || buoi < 1 || buoi > lop.soBuoi) {
		return false;
	}
	xoaSinhVienOS(lop.cayXepHang, sv);
	bool ketQua = suaDiemDanhSV(*sv, buoi, coMat);   // ben trong da cap nhat thong ke
	themSinhVienOS(lop.cayXepHang, sv);
	return ketQua;
}

// Cap nhat diem giua ky va cuoi ky: tuong tu diem danh, can go khoi `cayXepHang`
// truoc khi doi `diemGK`/`diemCK` va `capNhatThongKeSV`, sau do chen lai vao
// `cayXepHang` theo diem tong ket moi.
bool capNhatDiemSVTrongLop(QuanLyLop& lop, const string& mssv, double diemGK, double diemCK) {
	SinhVien* sv = timSVTrongLop(lop, mssv);
	if (sv == nullptr) {
		return false;
	}
	xoaSinhVienOS(lop.cayXepHang, sv);
	sv->diemGK = diemGK;
	sv->diemCK = diemCK;
	capNhatThongKeSV(*sv);
	themSinhVienOS(lop.cayXepHang, sv);
	return true;
}

// Sap xep lai thu tu con tro trong mang `dsSinhVien.ds` theo tieu chi `dungTruoc`.
void sapXepXepHangLop(QuanLyLop& lop) {
	for (int i = 0; i < lop.dsSinhVien.soLuong - 1; i++) {
		for (int j = i + 1; j < lop.dsSinhVien.soLuong; j++) {
			SinhVien* svI = lop.dsSinhVien.ds[i];
			SinhVien* svJ = lop.dsSinhVien.ds[j];
			if (svI != nullptr && svJ != nullptr && dungTruoc(svJ, svI)) {
				lop.dsSinhVien.ds[i] = svJ;
				lop.dsSinhVien.ds[j] = svI;
			}
		}
	}
}

// In tong quan si so, so buoi va thong tin tung sinh vien trong mang dong.
void inDanhSachLop(const QuanLyLop& lop) {
	cout << "=== DANH SACH LOP (Tong so buoi: " << lop.soBuoi << ", Si so: " << lop.dsSinhVien.soLuong << ") ===\n";
	if (lop.dsSinhVien.soLuong == 0) {
		cout << "Chua co sinh vien nao.\n";
		return;
	}
	for (int i = 0; i < lop.dsSinhVien.soLuong; i++) {
		SinhVien* sv = lop.dsSinhVien.ds[i];
		if (sv != nullptr) {
			cout << (i + 1) << ". " << sv->mssv << " | " << sv->hoTen
				<< " | GK: " << sv->diemGK << " | CK: " << sv->diemCK
				<< " | Co mat: " << sv->soBuoiCoMat << "/" << lop.soBuoi
				<< " | Tong ket: " << sv->tongKet << "\n";
		}
	}
}

// Duyet trung thu tu `cayXepHang` de kiem tra thu tu sap xep tren cay OS.
void inCayXepHangLop(const QuanLyLop& lop) {
	cout << "=== DUYET CAY XEP HANG (CayOS) ===\n";
	duyetTrungThuTuOS(lop.cayXepHang.goc);
}

// Giai phong bo nho theo thu tu:
// 1. Huy cac nut cua `cayXepHang` (`CayOS`).
// 2. Huy cac nut cua `gocAVL` (`CayAVL`).
// 3. Goi `giaiPhongMangDong` de xoa tung doi tuong `SinhVien` va mang `ds`
//    (vi `MangDong` la noi so huu thuc su cac con tro `SinhVien*`).
void giaiPhongQuanLyLop(QuanLyLop& lop) {
	giaiPhongCayOS(lop.cayXepHang);
	giaiPhongAVL(lop.gocAVL);
	lop.gocAVL = nullptr;
	giaiPhongMangDong(lop.dsSinhVien);
	lop.soBuoi = 0;
} 
