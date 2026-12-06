#include"CayOS.h"

// Lay chieu cao cua nut trong cay OS (nut rong tra ve 0)
int layChieuCaoOS(const NutOS* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return nut->ChieuCao;
}

// Tra ve 0 neu `nut == nullptr` de cong tong so nut o hai nhanh con chinh xac.
int laySoLuongNutOS(const NutOS* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return nut->soLuongNut;
}

// Cap nhat ca `ChieuCao` va `soLuongNut` cung luc sau khi gan con hoac xoay cay.
// Neu quen cap nhat `soLuongNut` thi truy van `SELECT(k)` va `RANK(sv)` se sai thu hang.
void capNhatNutOS(NutOS* nut) {
	if (nut == nullptr) {
		return;
	}
	int caoTrai = layChieuCaoOS(nut->trai);
	int caoPhai = layChieuCaoOS(nut->phai);
	nut->ChieuCao = 1 + (caoTrai > caoPhai ? caoTrai : caoPhai);
	nut->soLuongNut = 1 + laySoLuongNutOS(nut->trai) + laySoLuongNutOS(nut->phai);
}

// He so can bang duong (> 1) tuc nhanh trai cao hon; am (< -1) tuc nhanh phai cao hon.
int canBangOS(const NutOS* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return layChieuCaoOS(nut->trai) - layChieuCaoOS(nut->phai);
}

// Xoay phai quanh `nut`: cap nhat `nut` truoc roi cap nhat `traiCuaNut` sau
// de kich thuoc/chieu cao con duoc tinh dung truoc khi nut cha tong hop.
NutOS* xoayPhaiOS(NutOS* nut) {
	NutOS* traiCuaNut = nut->trai;
	nut->trai = traiCuaNut->phai;
	traiCuaNut->phai = nut;

	capNhatNutOS(nut);
	capNhatNutOS(traiCuaNut);
	return traiCuaNut;
}

// Xoay trai quanh `nut`: cap nhat `nut` truoc roi cap nhat `phaiCuaNut` sau.
NutOS* xoayTraiOS(NutOS* nut) {
	NutOS* phaiCuaNut = nut->phai;
	nut->phai = phaiCuaNut->trai;
	phaiCuaNut->trai = nut;

	capNhatNutOS(nut);
	capNhatNutOS(phaiCuaNut);
	return phaiCuaNut;
}

// Goi cap nhat nut va kiem tra 4 truong hop xoay AVL (LL, RR, LR, RL)
// de dung chung cho ca thao tac chen va xoa
NutOS* canBangLaiOS(NutOS* goc) {
	capNhatNutOS(goc);
	int canBang = canBangOS(goc);

	if (canBang > 1 && canBangOS(goc->trai) >= 0) {
		return xoayPhaiOS(goc);
	}
	if (canBang > 1 && canBangOS(goc->trai) < 0) {
		goc->trai = xoayTraiOS(goc->trai);
		return xoayPhaiOS(goc);
	}
	if (canBang < -1 && canBangOS(goc->phai) <= 0) {
		return xoayTraiOS(goc);
	}
	if (canBang < -1 && canBangOS(goc->phai) > 0) {
		goc->phai = xoayPhaiOS(goc->phai);
		return xoayTraiOS(goc);
	}
	return goc;
}

// Chen sinh vien vao cay theo tieu chi `dungTruoc(sv, goc->sv)`:
// - Neu cung con tro `sv` da ton tai thi `daThem = false` va khong chen trung.
NutOS* themNutOS(NutOS* goc, SinhVien* sv, bool& daThem) {
	if (goc == nullptr) {
		NutOS* nutMoi = new NutOS;
		nutMoi->sv = sv;
		daThem = true;
		return nutMoi;
	}
	if (goc->sv == sv) {          // da co sinh vien nay trong cay
		daThem = false;
		return goc;
	}
	if (dungTruoc(sv, goc->sv)) {
		goc->trai = themNutOS(goc->trai, sv, daThem);
	}
	else {
		goc->phai = themNutOS(goc->phai, sv, daThem);
	}
	if (!daThem) {
		return goc;
	}
	return canBangLaiOS(goc);
}

// Them sinh vien vao cay OS thong qua struct CayOS
void themSinhVienOS(CayOS& cay, SinhVien* sv) {
	if (sv == nullptr) {
		return;
	}
	bool daThem = false;
	cay.goc = themNutOS(cay.goc, sv, daThem);
}

// Nut co thu hang tot nhat trong cay con luon nam o nhanh trai cung.
NutOS* timNutNhoNhatOS(NutOS* goc) {
	NutOS* hienTai = goc;
	while (hienTai != nullptr && hienTai->trai != nullptr) {
		hienTai = hienTai->trai;
	}
	return hienTai;
}

// Xoa nut chua `sv` va can bang lai cay.
// vi tri nut trong cay phu thuoc thu hang (`dungTruoc`), nen neu diem
// cua `sv` thay doi thi can xoa nut cu khoi cay TRUOC khi doi diem roi chen lai.
NutOS* xoaNutOS(NutOS* goc, SinhVien* sv, bool& daXoa) {
	if (goc == nullptr) {
		daXoa = false;
		return nullptr;
	}
	if (goc->sv == sv) {
		daXoa = true;
		if (goc->trai == nullptr || goc->phai == nullptr) {
			NutOS* con = (goc->trai != nullptr) ? goc->trai : goc->phai;
			delete goc;
			return con;
		}
		else {
			NutOS* keTiep = timNutNhoNhatOS(goc->phai);
			goc->sv = keTiep->sv;
			bool xoaPhu = false;
			goc->phai = xoaNutOS(goc->phai, keTiep->sv, xoaPhu);
		}
	}
	else if (dungTruoc(sv, goc->sv)) {
		goc->trai = xoaNutOS(goc->trai, sv, daXoa);
	}
	else {
		goc->phai = xoaNutOS(goc->phai, sv, daXoa);
	}
	return canBangLaiOS(goc);
}

// Xoa sinh vien khoi cay OS
void xoaSinhVienOS(CayOS& cay, SinhVien* sv) {
	bool daXoa = false;
	cay.goc = xoaNutOS(cay.goc, sv, daXoa);
}

// SELECT(k): dua vao `soNutTrai` de quyet dinh re trai, chon nut hien tai
// (vi tri `soNutTrai + 1`) hay re phai va giam `viTriThuK` di `soNutTrai + 1`.
SinhVien* laySinhVienThuK(const NutOS* goc, int viTriThuK) {
	if (goc == nullptr || viTriThuK <= 0 || viTriThuK > goc->soLuongNut) {
		return nullptr;
	}
	int soNutTrai = laySoLuongNutOS(goc->trai);
	if (viTriThuK <= soNutTrai) {
		return laySinhVienThuK(goc->trai, viTriThuK);
	}
	if (viTriThuK == soNutTrai + 1) {
		return goc->sv;
	}
	return laySinhVienThuK(goc->phai, viTriThuK - soNutTrai - 1);
}
// RANK(sv): cong don so nut dung truoc moi khi di sang nhanh phai;
// khi gap `n->sv == sv`, thu hang chinh la `hang + laySoLuongNutOS(n->trai) + 1`.
int layThuHangSV(const NutOS* goc, const SinhVien* sv) {
	int hang = 0;
	const NutOS* n = goc;
	while (n != nullptr) {
		if (n->sv == sv) {
			return hang + laySoLuongNutOS(n->trai) + 1;
		}
		if (dungTruoc(sv, n->sv)) {
			n = n->trai;
		}
		else {
			hang = hang + laySoLuongNutOS(n->trai) + 1;
			n = n->phai;
		}
	}
	return -1;
}

// Duyet trung thu tu (trai -> goc -> phai) de lay `K` sinh vien theo thu hang
// tang dan va dung ngay khi `daLay >= K`.
void layTopKOS(const NutOS* goc, int K, SinhVien* ketQua[], int& daLay) {
	if (goc == nullptr || daLay >= K) {
		return;
	}
	layTopKOS(goc->trai, K, ketQua, daLay);
	if (daLay < K) {
		ketQua[daLay] = goc->sv;
		daLay++;
	}
	layTopKOS(goc->phai, K, ketQua, daLay);
}

// Duyet trung thu tu de in danh sach sinh vien theo thu hang.
void duyetTrungThuTuOS(const NutOS* goc) {
	if (goc == nullptr) {
		return;
	}
	duyetTrungThuTuOS(goc->trai);
	if (goc->sv != nullptr) {
		cout << goc->sv->mssv << " - " << goc->sv->hoTen
			<< " | Tong ket: " << goc->sv->tongKet << endl;
	}
	duyetTrungThuTuOS(goc->phai);
}

// Giai phong cac nut `NutOS` theo hau thu tu; khong `delete` `nut->sv` vi
// `SinhVien` duoc quan ly o noi khac.(nhu `MangDong`
// hoac module quan ly chinh)
void giaiPhongNutOS(NutOS* nut) {
	if (nut == nullptr) {
		return;
	}
	giaiPhongNutOS(nut->trai);
	giaiPhongNutOS(nut->phai);
	delete nut;
}
// Giai phong toan bo cay OS va reset `cay.goc` ve `nullptr`.
void giaiPhongCayOS(CayOS& cay) {
	giaiPhongNutOS(cay.goc);
	cay.goc = nullptr;
}
