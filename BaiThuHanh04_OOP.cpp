#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <stdexcept>
using namespace std;

// LOP CO SO
class PhuongTien {
protected:
    int maXe, gioVao, soGioDo;

    bool laGioCaoDiem(int gio) const {
        return (gio >= 7 && gio < 9) || (gio >= 17 && gio < 19);
    }

    double tinhPhiDieuChinh(double donGia) const {
        double tong = 0;
        for (int i = 0; i < soGioDo; i++) {
            int gio = (gioVao + i) % 24;
            double phi = donGia;

            if (laGioCaoDiem(gio)) {
                if (i < 2) phi *= 1.30;
            } else {
                if (i < 2) phi *= 0.95;
                else phi *= 0.90;
            }
            tong += phi;
        }
        return tong;
    }

public:
    PhuongTien(int ma, int gio, int soGio) {
        if (gio < 0 || gio > 23 || soGio < 1 || soGio > 23)
            throw invalid_argument("Thong tin gio khong hop le!");
        maXe = ma;
        gioVao = gio;
        soGioDo = soGio;
    }

    virtual ~PhuongTien() {}
    int layMaXe() const { return maXe; }
    virtual double tinhPhi() const = 0;
    virtual void hienThi() const = 0;
    virtual string layLoaiXe() const = 0;
};

// CAC LOAI PHUONG TIEN
class OTo : public PhuongTien {
    int soChoNgoi;
public:
    OTo(int ma, int gio, int soGio, int soCho)
        : PhuongTien(ma, gio, soGio) {
        if (soCho <= 0) throw invalid_argument("So cho khong hop le!");
        soChoNgoi = soCho;
    }

    double tinhPhi() const { return tinhPhiDieuChinh(6.0); }

    void hienThi() const {
        cout << left << setw(10) << maXe << setw(12) << "O To"
             << setw(10) << gioVao << setw(10) << soGioDo
             << setw(10) << soChoNgoi << setw(10) << "-"
             << fixed << setprecision(2) << tinhPhi() << endl;
    }

    string layLoaiXe() const { return "OTo"; }
};

class XeMay : public PhuongTien {
    int dungTich;
public:
    XeMay(int ma, int gio, int soGio, int cc)
        : PhuongTien(ma, gio, soGio) {
        if (cc <= 0) throw invalid_argument("Dung tich khong hop le!");
        dungTich = cc;
    }

    double tinhPhi() const { return tinhPhiDieuChinh(4.0); }

    void hienThi() const {
        cout << left << setw(10) << maXe << setw(12) << "Xe May"
             << setw(10) << gioVao << setw(10) << soGioDo
             << setw(10) << "-" << setw(10) << dungTich
             << fixed << setprecision(2) << tinhPhi() << endl;
    }

    string layLoaiXe() const { return "XeMay"; }
};

class XeDap : public PhuongTien {
    bool xeDien;
public:
    XeDap(int ma, int gio, int soGio, bool dien)
        : PhuongTien(ma, gio, soGio) {
        xeDien = dien;
    }

    double tinhPhi() const { return tinhPhiDieuChinh(2.0); }

    void hienThi() const {
        cout << left << setw(10) << maXe << setw(12) << "Xe Dap"
             << setw(10) << gioVao << setw(10) << soGioDo
             << setw(10) << "-" << setw(10) << "-"
             << fixed << setprecision(2) << tinhPhi()
             << "  " << (xeDien ? "Xe dien" : "Xe thuong") << endl;
    }

    string layLoaiXe() const { return "XeDap"; }
};

// LOP QUAN LY MOT BAI DO
class BaiDoXe {
    int maBaiDo;
    char kichThuoc;
    int sucChua, soLuongXe;
    PhuongTien **dsXe;

    BaiDoXe(const BaiDoXe&);
    BaiDoXe& operator=(const BaiDoXe&);

    void tangSucChua() {
        int moi = sucChua * 2;
        PhuongTien **tam = new PhuongTien*[moi];
        for (int i = 0; i < soLuongXe; i++) tam[i] = dsXe[i];
        delete[] dsXe;
        dsXe = tam;
        sucChua = moi;
    }

public:
    BaiDoXe(int ma, char kt, int sucChuaMoi) {
        if (sucChuaMoi <= 0) throw invalid_argument("Suc chua phai lon hon 0!");
        maBaiDo = ma;
        kichThuoc = kt;
        sucChua = sucChuaMoi;
        soLuongXe = 0;
        dsXe = new PhuongTien*[sucChua];
    }

    ~BaiDoXe() {
        for (int i = 0; i < soLuongXe; i++) delete dsXe[i];
        delete[] dsXe;
    }

    int layMaBaiDo() const { return maBaiDo; }
    int laySoLuongXe() const { return soLuongXe; }

    bool themXe(PhuongTien *xe) {
        if (xe == NULL) return false;

        for (int i = 0; i < soLuongXe; i++) {
            if (dsXe[i]->layMaXe() == xe->layMaXe()) {
                cout << "Ma xe da ton tai trong bai do nay!\n";
                return false;
            }
        }

        if (soLuongXe == sucChua) tangSucChua();
        dsXe[soLuongXe++] = xe;
        return true;
    }

    void xoaXe(int ma) {
        for (int i = 0; i < soLuongXe; i++) {
            if (dsXe[i]->layMaXe() == ma) {
                delete dsXe[i];
                for (int j = i; j < soLuongXe - 1; j++)
                    dsXe[j] = dsXe[j + 1];
                soLuongXe--;
                cout << "Da lay xe ra khoi bai!\n";
                return;
            }
        }
        cout << "Khong tim thay xe!\n";
    }

    void hienThiDanhSachXe() const {
        if (soLuongXe == 0) {
            cout << "Bai do chua co xe!\n";
            return;
        }

        cout << left << setw(10) << "Ma xe" << setw(12) << "Loai xe"
             << setw(10) << "Gio vao" << setw(10) << "So gio"
             << setw(10) << "So cho" << setw(10) << "Phan khoi"
             << "Phi do\n";
        for (int i = 0; i < soLuongXe; i++) dsXe[i]->hienThi();
    }

    void hienThiThongTin() const {
        cout << "\nMa bai do: " << maBaiDo
             << "\nKich thuoc: " << kichThuoc
             << "\nSuc chua hien tai: " << sucChua
             << "\nSo xe: " << soLuongXe << endl;
        hienThiDanhSachXe();
    }

    void hienThiXeTheoLoai(const string& loai) const {
        bool co = false;
        for (int i = 0; i < soLuongXe; i++) {
            if (dsXe[i]->layLoaiXe() == loai) {
                dsXe[i]->hienThi();
                co = true;
            }
        }
        if (!co) cout << "Khong co xe thuoc loai nay!\n";
    }

    double tinhTongPhi() const {
        double tong = 0;
        for (int i = 0; i < soLuongXe; i++) tong += dsXe[i]->tinhPhi();
        return tong;
    }
};

// LOP QUAN LY TOAN BO HE THONG
class GiaoDienHeThong {
    BaiDoXe **dsBaiDo;
    int sucChua, soLuong;

    GiaoDienHeThong(const GiaoDienHeThong&);
    GiaoDienHeThong& operator=(const GiaoDienHeThong&);

    void tangSucChua() {
        int moi = sucChua * 2;
        BaiDoXe **tam = new BaiDoXe*[moi];
        for (int i = 0; i < soLuong; i++) tam[i] = dsBaiDo[i];
        delete[] dsBaiDo;
        dsBaiDo = tam;
        sucChua = moi;
    }

    int nhapSo(const string& loiDan) {
        int n;
        while (true) {
            cout << loiDan;
            if (cin >> n) return n;
            cout << "Vui long nhap so nguyen!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    BaiDoXe* timBaiDo(int ma) const {
        for (int i = 0; i < soLuong; i++)
            if (dsBaiDo[i]->layMaBaiDo() == ma) return dsBaiDo[i];
        return NULL;
    }

public:
    GiaoDienHeThong() {
        sucChua = 2;
        soLuong = 0;
        dsBaiDo = new BaiDoXe*[sucChua];
    }

    ~GiaoDienHeThong() {
        for (int i = 0; i < soLuong; i++) delete dsBaiDo[i];
        delete[] dsBaiDo;
    }

    void taoBaiDo() {
        int ma = nhapSo("Nhap ma bai do: ");
        if (timBaiDo(ma) != NULL) {
            cout << "Ma bai do da ton tai!\n";
            return;
        }

        char kt;
        cout << "Nhap kich thuoc (S/M/L): ";
        cin >> kt;
        int suc = nhapSo("Nhap suc chua ban dau: ");

        try {
            BaiDoXe *bai = new BaiDoXe(ma, kt, suc);
            if (soLuong == sucChua) tangSucChua();
            dsBaiDo[soLuong++] = bai;
            cout << "Tao bai do thanh cong!\n";
        } catch (const exception& e) {
            cout << "Loi: " << e.what() << endl;
        }
    }

    void themXe() {
        int maBai = nhapSo("Nhap ma bai do: ");
        BaiDoXe *bai = timBaiDo(maBai);
        if (bai == NULL) {
            cout << "Khong tim thay bai do!\n";
            return;
        }

        cout << "1. O To\n2. Xe May\n3. Xe Dap\n";
        int loai = nhapSo("Chon loai xe: ");
        int ma = nhapSo("Nhap ma xe: ");
        int gio = nhapSo("Nhap gio vao (0-23): ");
        int soGio = nhapSo("Nhap so gio do (1-23): ");

        PhuongTien *xe = NULL;
        try {
            if (loai == 1) {
                int cho = nhapSo("Nhap so cho ngoi: ");
                xe = new OTo(ma, gio, soGio, cho);
            } else if (loai == 2) {
                int cc = nhapSo("Nhap dung tich xi-lanh: ");
                xe = new XeMay(ma, gio, soGio, cc);
            } else if (loai == 3) {
                int dien = nhapSo("Xe dap dien? (1: Co, 0: Khong): ");
                if (dien != 0 && dien != 1) {
                    cout << "Lua chon khong hop le!\n";
                    return;
                }
                xe = new XeDap(ma, gio, soGio, dien == 1);
            } else {
                cout << "Loai xe khong hop le!\n";
                return;
            }

            if (bai->themXe(xe)) {
                cout << "Them xe thanh cong!\n";
            } else {
                delete xe;
            }
        } catch (const exception& e) {
            cout << "Loi: " << e.what() << endl;
            delete xe;
        }
    }

    void xoaBaiDo() {
        int ma = nhapSo("Nhap ma bai do can xoa: ");
        for (int i = 0; i < soLuong; i++) {
            if (dsBaiDo[i]->layMaBaiDo() == ma) {
                delete dsBaiDo[i];
                for (int j = i; j < soLuong - 1; j++)
                    dsBaiDo[j] = dsBaiDo[j + 1];
                soLuong--;
                cout << "Da xoa bai do va cac xe ben trong!\n";
                return;
            }
        }
        cout << "Khong tim thay bai do!\n";
    }

    void layXeRa() {
        int maBai = nhapSo("Nhap ma bai do: ");
        BaiDoXe *bai = timBaiDo(maBai);
        if (bai == NULL) {
            cout << "Khong tim thay bai do!\n";
            return;
        }
        bai->xoaXe(nhapSo("Nhap ma xe can lay ra: "));
    }

    void hienThiTatCa() const {
        if (soLuong == 0) {
            cout << "Chua co bai do xe!\n";
            return;
        }
        for (int i = 0; i < soLuong; i++) {
            cout << "\n===== BAI DO " << i + 1 << " =====\n";
            dsBaiDo[i]->hienThiThongTin();
        }
    }

    void hienThiTheoBai() const {
        int ma;
        cout << "Nhap ma bai do: ";
        cin >> ma;
        BaiDoXe *bai = timBaiDo(ma);
        if (bai == NULL) cout << "Khong tim thay bai do!\n";
        else bai->hienThiDanhSachXe();
    }

    void lietKeTheoLoai() const {
        cout << "1. O To\n2. Xe May\n3. Xe Dap\n";
        int loai;
        cout << "Chon loai xe: ";
        cin >> loai;

        string ten;
        if (loai == 1) ten = "OTo";
        else if (loai == 2) ten = "XeMay";
        else if (loai == 3) ten = "XeDap";
        else {
            cout << "Lua chon khong hop le!\n";
            return;
        }

        for (int i = 0; i < soLuong; i++) {
            cout << "\nBai do " << dsBaiDo[i]->layMaBaiDo() << ":\n";
            dsBaiDo[i]->hienThiXeTheoLoai(ten);
        }
    }

    void tinhPhiTrungBinh() const {
        double tong = 0;
        int dem = 0;
        for (int i = 0; i < soLuong; i++) {
            tong += dsBaiDo[i]->tinhTongPhi();
            dem += dsBaiDo[i]->laySoLuongXe();
        }

        if (dem == 0) cout << "Chua co xe de tinh phi!\n";
        else {
            cout << fixed << setprecision(2)
                 << "Tong so xe: " << dem
                 << "\nTong phi do: " << tong
                 << "\nPhi trung binh: " << tong / dem << endl;
        }
    }

    void chayChuongTrinh() {
        int chon;
        do {
            cout << "\n===== QUAN LY BAI DO XE =====\n"
                 << "1. Tao bai do xe moi\n"
                 << "2. Them xe vao bai do\n"
                 << "3. Xoa bai do xe\n"
                 << "4. Lay xe ra khoi bai\n"
                 << "5. Hien thi tat ca bai do\n"
                 << "6. Hien thi xe theo bai do\n"
                 << "7. Liet ke xe theo loai\n"
                 << "8. Tinh phi do xe trung binh\n"
                 << "9. Thoat\n";

            chon = nhapSo("Nhap lua chon: ");
            switch (chon) {
                case 1: taoBaiDo(); break;
                case 2: themXe(); break;
                case 3: xoaBaiDo(); break;
                case 4: layXeRa(); break;
                case 5: hienThiTatCa(); break;
                case 6: hienThiTheoBai(); break;
                case 7: lietKeTheoLoai(); break;
                case 8: tinhPhiTrungBinh(); break;
                case 9: cout << "Da thoat chuong trinh!\n"; break;
                default: cout << "Lua chon khong hop le!\n";
            }
        } while (chon != 9);
    }
};

int main() {
    GiaoDienHeThong heThong;
    heThong.chayChuongTrinh();
    return 0;
}

