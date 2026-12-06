#include"CayAVL.h"

// Cap phat va khoi tao 1 nut AVL moi chua con tro sinh vien
NutAVL* taoNutAVL(SinhVien* sv) {
	NutAVL* nut = new NutAVL;
	nut->sv = sv;
	nut->trai = nullptr;
	nut->phai = nullptr;
	nut->chieuCao = 1;
	return nut;
}

// Lay chieu cao cua nut (nut rong tra ve 0)
int chieuCaoAVL(const NutAVL* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return nut->chieuCao;
}

// He so can bang duong (> 1) nghia la nhanh trai cao hon; am (< -1) nghia la nhanh phai cao hon.
int canBangAVL(const NutAVL* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return chieuCaoAVL(nut->trai) - chieuCaoAVL(nut->phai);
}

// Chieu cao cua mot nut bang 1 + chieu cao lon nhat cua hai cay con.
void capNhatChieuCaoNut(NutAVL* nut) {
	if (nut == nullptr) {
		return;
	}
	int trai = chieuCaoAVL(nut->trai);
	int phai = chieuCaoAVL(nut->phai);
	nut->chieuCao = 1 + (trai > phai ? trai : phai);
}

// Xoay phai quanh `nut`: dua `traiCuaNut` len lam goc moi, chuyen cay con phai
// cua `traiCuaNut` sang lam con trai cua `nut`. Cap nhat chieu cao `nut` truoc
// roi moi cap nhat `traiCuaNut` vi `nut` da tro thanh con cua `traiCuaNut`.
NutAVL* xoayPhaiAVL(NutAVL* nut) {
	NutAVL* traiCuaNut = nut->trai;
	nut->trai = traiCuaNut->phai;
	traiCuaNut->phai = nut;

	capNhatChieuCaoNut(nut);
	capNhatChieuCaoNut(traiCuaNut);
	return traiCuaNut;
}

// Xoay trai quanh `nut`: dua `phaiCuaNut` len lam goc moi, chuyen cay con trai
// cua `phaiCuaNut` sang lam con phai cua `nut`. Cap nhat chieu cao `nut` truoc
// roi moi cap nhat `phaiCuaNut`.
NutAVL* xoayTraiAVL(NutAVL* nut) {
	NutAVL* phaiCuaNut = nut->phai;
	nut->phai = phaiCuaNut->trai;
	phaiCuaNut->trai = nut;

	capNhatChieuCaoNut(nut);
	capNhatChieuCaoNut(phaiCuaNut);
	return phaiCuaNut;
}

// Chen sinh vien theo `mssv`:
// - Neu trung `mssv` thi bo qua (tra ve `goc` hien tai) de khong chen trung khoa.
// - Sau khi chen de quy, cap nhat chieu cao va kiem tra 4 truong hop mat can bang:
//   LL (xoay phai), RR (xoay trai), LR (xoay trai con trai roi xoay phai goc),
//   RL (xoay phai con phai roi xoay trai goc).
NutAVL* themAVL(NutAVL* goc, SinhVien* sv) {
	if (sv == nullptr) {
		return goc;
	}
	if (goc == nullptr) {
		return taoNutAVL(sv);
	}
	if (sv->mssv < goc->sv->mssv) {
		goc->trai = themAVL(goc->trai, sv);
	}
	else if (sv->mssv > goc->sv->mssv) {
		goc->phai = themAVL(goc->phai, sv);
	}
	else {
		return goc;
	}

	capNhatChieuCaoNut(goc);
	int canBang = canBangAVL(goc);

	// Left-Left (LL)
	if (canBang > 1 && sv->mssv < goc->trai->sv->mssv) {
		return xoayPhaiAVL(goc);
	}

	// Right-Right (RR)
	if (canBang < -1 && sv->mssv > goc->phai->sv->mssv) {
		return xoayTraiAVL(goc);
	}

	// Left-Right (LR)
	if (canBang > 1 && sv->mssv > goc->trai->sv->mssv) {
		goc->trai = xoayTraiAVL(goc->trai);
		return xoayPhaiAVL(goc);
	}

	// Right-Left (RL)
	if (canBang < -1 && sv->mssv < goc->phai->sv->mssv) {
		goc->phai = xoayPhaiAVL(goc->phai);
		return xoayTraiAVL(goc);
	}
	return goc;
}

// Nut co `mssv` nho nhat nam o nhanh trai cung cua cay con.
NutAVL* timNutNhoNhat(NutAVL* goc) {
	NutAVL* hienTai = goc;
	while (hienTai != nullptr && hienTai->trai != nullptr) {
		hienTai = hienTai->trai;
	}
	return hienTai;
}

// Xoa nut theo `mssv` theo chuan BST:
// - 0 hoac 1 con: tra ve con khac null (hoac null) va `delete goc`.
// - 2 con: lay nut nho nhat ben phai (`ketTiep`) thay gia tri `sv`, roi xoa `ketTiep` o nhanh phai.
// Cuoi cung cap nhat chieu cao va can bang lai cay.
NutAVL* xoaAVL(NutAVL* goc, const string& mssv) {
	if (goc == nullptr) {
		return nullptr;
	}
	if (mssv < goc->sv->mssv) {
		goc->trai = xoaAVL(goc->trai, mssv);
	}
	else if (mssv > goc->sv->mssv) {
		goc->phai = xoaAVL(goc->phai, mssv);
	}
	else {
		if (goc->trai == nullptr || goc->phai == nullptr) {
			NutAVL* con = (goc->trai != nullptr) ? goc->trai : goc->phai;
			delete goc;
			return con;
		}
		else {
			NutAVL* ketTiep = timNutNhoNhat(goc->phai);
			goc->sv = ketTiep->sv;
			goc->phai = xoaAVL(goc->phai, ketTiep->sv->mssv);
		}
	}

	capNhatChieuCaoNut(goc);
	int canBang = canBangAVL(goc);

	if (canBang > 1 && canBangAVL(goc->trai) >= 0) {
		return xoayPhaiAVL(goc);
	}
	if (canBang > 1 && canBangAVL(goc->trai) < 0) {
		goc->trai = xoayTraiAVL(goc->trai);
		return xoayPhaiAVL(goc);
	}
	if (canBang < -1 && canBangAVL(goc->phai) <= 0) {
		return xoayTraiAVL(goc);
	}
	if (canBang < -1 && canBangAVL(goc->phai) > 0) {
		goc->phai = xoayPhaiAVL(goc->phai);
		return xoayTraiAVL(goc);
	}
	return goc;
}

// Tim kiem nhi phan theo `mssv` tren cay can bang AVL
NutAVL* timAVL(const NutAVL* goc, const string& mssv) {
	if (goc == nullptr) {
		return nullptr;
	}
	if (mssv == goc->sv->mssv) {
		return const_cast<NutAVL*>(goc);
	}
	if (mssv < goc->sv->mssv) {
		return timAVL(goc->trai, mssv);
	}
	return timAVL(goc->phai, mssv);
}

// Duyet trai -> goc -> phai giup liet ke sinh vien theo `mssv` tang dan
void inThuTuAVL(const NutAVL* goc) {
	if (goc == nullptr) {
		return;
	}
	inThuTuAVL(goc->trai);
	if (goc->sv != nullptr) {
		cout << goc->sv->mssv << " - " << goc->sv->hoTen
			<< " | Tong ket: " << goc->sv->tongKet << endl;
	}
	inThuTuAVL(goc->phai);
}

// Giai phong theo thu tu hau thu tu (postorder: trai -> phai -> goc) de huy
// het cac nut con truoc khi huy nut cha. Khong huy `goc->sv` tai day de tranh
// double-free neu `SinhVien` do `MangDong` (hoac module quan ly) giai phong.
void giaiPhongAVL(NutAVL* goc) {
	if (goc == nullptr) {
		return;
	}
	giaiPhongAVL(goc->trai);
	giaiPhongAVL(goc->phai);
	delete goc;
}

// Duyet trung thu tu de do cac con tro `SinhVien*` vao mang `ds` theo thu tu `mssv`.
void layTatCaSinhVienAVL(const NutAVL* goc, SinhVien* ds[], int& soLuong) {
	if (goc == nullptr) {
		return;
	}
	layTatCaSinhVienAVL(goc->trai, ds, soLuong);
	ds[soLuong] = goc->sv;
	soLuong++;
	layTatCaSinhVienAVL(goc->phai, ds, soLuong);
}