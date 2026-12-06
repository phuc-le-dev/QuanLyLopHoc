#include"MangDong.h"

// Kiem tra chi so `viTri` hop le truoc khi truy cap, sai vi tri tra ve nullptr
SinhVien* laySinhVienTai(const MangDong& md, int viTri) {
	if (viTri < 0 || viTri >= md.soLuong) {
		return nullptr;
	}
	return md.ds[viTri];
}

// Chi mo rong khi `sucChuaMoi > md.sucChua`.
// Tao mang moi, sao chep cac con tro da co, khoi tao phan du la `nullptr`
// de tranh con tro rac, sau do `delete[] md.ds` (khong `delete` tung SinhVien
// vi doi tuong sinh vien van dang duoc su dung).
void moRongMangDong(MangDong& md, int sucChuaMoi) {
	if (sucChuaMoi <= md.sucChua) {
		return;
	}
	SinhVien** mangMoi = new SinhVien * [sucChuaMoi];
	for (int i = 0; i < md.soLuong; i++) {
		mangMoi[i] = md.ds[i];
	}
	for (int i = md.soLuong; i < sucChuaMoi; i++) {
		mangMoi[i] = nullptr;
	}
	delete[] md.ds;
	md.ds = mangMoi;
	md.sucChua = sucChuaMoi;
}


// Them sinh vien vao cuoi mang dong:
// 1. Tu choi neu `sv == nullptr`.
// 2. Kiem tra trung `mssv` de dam bao moi sinh vien chi xuat hien mot lan.
bool themSinhVien(MangDong& md, SinhVien* sv) {
	if (sv == nullptr) {
		return false;
	}
	if (timViTriTheoMSSV(md, sv->mssv) != -1) {
		return false;
	}
	if (md.soLuong == md.sucChua) {
		int sucChuaTiep = (md.sucChua == 0) ? 4 : md.sucChua * 2;
		moRongMangDong(md, sucChuaTiep);
	}
	md.ds[md.soLuong] = sv;
	md.soLuong++;
	return true;
}


// Tim chi so sinh vien theo mssv, tra ve -1 neu khong tim thay
int timViTriTheoMSSV(const MangDong& md, const string& mssv) {
	for (int i = 0; i < md.soLuong; i++) {
		if (md.ds[i] != nullptr && md.ds[i]->mssv == mssv) {
			return i;
		}
	}
	return -1;
}

// Xoa phan tu theo `mssv` va dich cac phan tu phia sau sang trai de giu mang lien tuc.
bool xoaSinhVienTheoMSSV(MangDong& md, const string& mssv, bool giaiPhongVungNho) {
	int viTri = timViTriTheoMSSV(md, mssv);
	if (viTri == -1) {
		return false;
	}
	// Tham so `giaiPhongVungNho` cho phep chon co huy doi tuong `SinhVien` hay chi
    // go bo tham chieu khoi mang dong (vi du khi sinh vien duoc chia se o cau truc khac).
	if (giaiPhongVungNho && md.ds[viTri] != nullptr) {
		xoaDuLieuSV(*md.ds[viTri]);
		delete md.ds[viTri];
	}
	for (int i = viTri; i < md.soLuong - 1; i++) {
		md.ds[i] = md.ds[i + 1];
	}
	md.ds[md.soLuong - 1] = nullptr;
	md.soLuong--;
	return true;
}

// Giai phong sach bo nho: xoa danh sach lien ket ben trong tung SinhVien qua
// `xoaDuLieuSV`, huy tung con tro SinhVien, sau do huy mang con tro `md.ds`
// va reset cac truong ve trang thai rong an toan.
void giaiPhongMangDong(MangDong& md) {
	for (int i = 0; i < md.soLuong; i++) {
		if (md.ds[i] != nullptr) {
			xoaDuLieuSV(*md.ds[i]);
			delete md.ds[i];
			md.ds[i] = nullptr;
		}
	}
	delete[] md.ds;
	md.ds = nullptr;
	md.soLuong = 0;
	md.sucChua = 0;
}