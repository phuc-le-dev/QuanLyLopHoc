#include"DanhSachLienKet.h"

// Duyet tu `dau` den het danh sach de kiem tra `buoi` da duoc ghi nhan chua.
// Muc tieu: ngan viec mot sinh vien bi ghi 2 ban ghi cho cung mot buoi hoc.
bool daCoBuoi(const DanhSachLienKet& ds, int buoi) {
	BuoiDiemDanh* p = ds.dau;
	while (p != nullptr) {
		if (p->buoi == buoi) {
			return true;
		}
		p = p->next;
	}
	return false;
}

// Them buoi hoc moi vao cuoi danh sach de bao toan thu tu thoi gian.
// Neu buoi da ton tai thi tra ve false de tang nghiep vu (SinhVien) xu ly canh bao.
bool themBuoi(DanhSachLienKet& ds, int buoi, bool coMat) {
	if (daCoBuoi(ds, buoi)) {
		return false;
	}
	BuoiDiemDanh* nodeMoi = new BuoiDiemDanh;
	nodeMoi->buoi = buoi;
	nodeMoi->coMat = coMat;
	nodeMoi->next = nullptr;
	// Truong hop danh sach dang rong: ca `dau` va `cuoi` cung tro vao nut moi
	if (ds.dau == nullptr) {
		ds.dau = ds.cuoi = nodeMoi;
	}
	else {
		// Danh sach da co phan tu: noi vao sau `cuoi` va cap nhat lai `ds.cuoi`
		ds.cuoi->next = nodeMoi;
		ds.cuoi = nodeMoi;
	}
	return true;
}

// Tim nut theo so `buoi` va doi trang thai `coMat` thanh `coMatMoi`.
// Tra ve false neu khong tim thay buoi hoc can cap nhat.
bool capNhatBuoi(DanhSachLienKet& ds, int buoi, bool coMatMoi) {
	BuoiDiemDanh* p = ds.dau;
	while (p != nullptr) {
		if (p->buoi == buoi) {
			p->coMat = coMatMoi;
			return true;
		}
		p = p->next;
	}
	return false;
}

//dem tong so buoi va so buoi co mat /vang bang cach duyet ds
int demTongBuoi(const DanhSachLienKet& ds) {
	int dem = 0;
	for (BuoiDiemDanh* p = ds.dau; p != nullptr; p = p->next) {
		dem++;
	}
	return dem;
}

// Duyet tung nut va chi tang bien dem khi sinh vien co mat (`p->coMat == true`).
int demSoCoMat(const DanhSachLienKet& ds) {
	int dem = 0;
	for (BuoiDiemDanh* p = ds.dau; p != nullptr; p = p->next) {
		if (p->coMat) {
			dem++;
		}
	}
	return dem;
}

// Tinh so buoi vang bang cach lay tong so buoi tru di so buoi co mat.
int soBuoiVang(const DanhSachLienKet& ds) {
	return demTongBuoi(ds) - demSoCoMat(ds);
}

// Quy doi so buoi co mat ra ty le phan tram (0..100).
// Ep kieu `(double)` de phep chia ra so thuc, tranh chia nguyen bi mat phan le,
// dong thoi chan truong hop `tong == 0` de tranh chia cho 0.
double tinhPhanTram(const DanhSachLienKet& ds) {
	int tong = demTongBuoi(ds);
	if (tong == 0) {
		return 0.0;
	}
	return (double)demSoCoMat(ds) * 100.0 / tong;
}

// Giai phong lan luot tung nut bang `delete` (luu dia chi nut ke tiep vao `tam`
// truoc khi huy) de tranh loi truy cap vung nho da giai phong va chong memory leak.
void xoaTatCa(DanhSachLienKet& ds) {
	BuoiDiemDanh* p = ds.dau;
	while (p != nullptr) {
		BuoiDiemDanh* tam = p;
		p = p->next;
		delete tam;
	}
	ds.dau = nullptr;
	ds.cuoi = nullptr;

}