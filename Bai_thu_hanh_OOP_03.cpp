#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
class phuongTien {
private:
    int maXe;
    string loaiXe;
    int gioVao;
    int tgDo;

public:
    phuongTien() : maXe(0), loaiXe(""), gioVao(0), tgDo(0) {}

    phuongTien(int ma, string loai, int gio, int tg)
        : maXe(ma), loaiXe(loai), gioVao(gio), tgDo(tg) {}

    int layMaXe() const {
        return maXe;
    }

    string layLoaiXe() const {
        return loaiXe;
    }

    double tinhPhi() const {
        double gia = (loaiXe == "Car") ? 6.0 :
                     (loaiXe == "Motorcycle") ? 4.0 : 2.0;

        bool caoDiem = (gioVao >= 6 && gioVao <= 9) ||
                       (gioVao >= 15 && gioVao <= 18);

        double tong = 0;

        for (int h = 0; h < tgDo; ++h) {
            if (h < 2)
                tong += gia * (caoDiem ? 1.30 : 0.95);
            else
                tong += gia * 0.90;
        }

        return tong;
    }

    void hienThi() const {
        cout << "  ID: " << maXe << " | " << loaiXe
             << " | " << gioVao << "h | " << tgDo << "h"
             << " | Phi: $" << fixed << setprecision(2)
             << tinhPhi() << "\n";
    }
};

class baiXe {
private:
    int maBai;
    char kichThuoc;
    int sucChua;
    int soXe;
    phuongTien** dsXe;
    void giaiPhong() {
        for (int i = 0; i < soXe; ++i) {
            delete dsXe[i];
            dsXe[i] = NULL;
        }
        delete[] dsXe;
        dsXe = NULL;
        soXe = 0;
    }

    void moRong(int sucChuaMoi) {
        phuongTien** mangMoi =
            new phuongTien*[sucChuaMoi];

        for (int i = 0; i < sucChuaMoi; ++i)
            mangMoi[i] = NULL;

        for (int i = 0; i < soXe; ++i)
            mangMoi[i] = dsXe[i];

        delete[] dsXe;

        dsXe = mangMoi;
        sucChua = sucChuaMoi;
    }

public:
    baiXe() : maBai(0), kichThuoc('S'),
        sucChua(1), soXe(0),
        dsXe(new phuongTien*[1]) {

        dsXe[0] = NULL;
    }

    baiXe(int ma, char kt) : maBai(ma),
        kichThuoc(kt),
        sucChua((kt == 'S' || kt == 's') ? 1 :
                (kt == 'M' || kt == 'm') ? 2 : 3),
        soXe(0),
        dsXe(new phuongTien*[sucChua]) {

        for (int i = 0; i < sucChua; ++i)
            dsXe[i] = NULL;
    }

    ~baiXe() {
        giaiPhong();
    }

    baiXe(const baiXe& other)
        : maBai(other.maBai),
          kichThuoc(other.kichThuoc),
          sucChua(other.sucChua),
          soXe(other.soXe),
          dsXe(new phuongTien*[other.sucChua]) {

        for (int i = 0; i < sucChua; ++i)
            dsXe[i] = NULL;

        for (int i = 0; i < soXe; ++i)
            dsXe[i] = new phuongTien(*other.dsXe[i]);
    }

    baiXe& operator=(const baiXe& other) {
        if (this != &other) {
            giaiPhong();

            maBai = other.maBai;
            kichThuoc = other.kichThuoc;
            sucChua = other.sucChua;
            soXe = other.soXe;

            dsXe = new phuongTien*[sucChua];

            for (int i = 0; i < sucChua; ++i)
                dsXe[i] = NULL;

            for (int i = 0; i < soXe; ++i)
                dsXe[i] = new phuongTien(*other.dsXe[i]);
        }

        return *this;
    }

    int layMa() const {
        return maBai;
    }

    bool them(const phuongTien& v) {
        if (soXe == sucChua)
            moRong(sucChua * 2);

        dsXe[soXe] = new phuongTien(v);
        ++soXe;

        return true;
    }

    bool xoa(int maXe) {
        for (int i = 0; i < soXe; ++i) {
            if (dsXe[i]->layMaXe() == maXe) {

                delete dsXe[i];
                dsXe[i] = NULL;

                for (int j = i; j < soXe - 1; ++j)
                    dsXe[j] = dsXe[j + 1];

                dsXe[soXe - 1] = NULL;
                --soXe;

                return true;
            }
        }

        return false;
    }

    bool coLoai(const string& loai,
                int& dem, double& tong) const {

        dem = 0;
        tong = 0;

        for (int i = 0; i < soXe; ++i) {
            if (dsXe[i]->layLoaiXe() == loai) {
                ++dem;
                tong += dsXe[i]->tinhPhi();
            }
        }

        return dem > 0;
    }

    void lietKeLoai(const string& loai) const {
        for (int i = 0; i < soXe; ++i) {
            if (dsXe[i]->layLoaiXe() == loai)
                dsXe[i]->hienThi();
        }
    }

    void hienThi() const {
        cout << "Bai " << maBai << " ["
             << kichThuoc << "] "
             << soXe << "/" << sucChua << " xe\n";

        for (int i = 0; i < soXe; ++i)
            dsXe[i]->hienThi();
    }
};

class SystemInterface {
private:
    int sucChuaBai;
    int soBai;
    baiXe** dsBai;

    void moRongHeThong(int sucChuaMoi) {
        baiXe** mangMoi =
            new baiXe*[sucChuaMoi];

        for (int i = 0; i < sucChuaMoi; ++i)
            mangMoi[i] = NULL;

        for (int i = 0; i < soBai; ++i)
            mangMoi[i] = dsBai[i];

        delete[] dsBai;

        dsBai = mangMoi;
        sucChuaBai = sucChuaMoi;
    }

public:
    SystemInterface() : sucChuaBai(5),
        soBai(0), dsBai(new baiXe*[5]) {

        for (int i = 0; i < sucChuaBai; ++i)
            dsBai[i] = NULL;
    }

    ~SystemInterface() {
        for (int i = 0; i < soBai; ++i) {
            delete dsBai[i];
            dsBai[i] = NULL;
        }

        delete[] dsBai;
        dsBai = NULL;
    }

    SystemInterface(const SystemInterface& other)
        : sucChuaBai(other.sucChuaBai),
          soBai(other.soBai),
          dsBai(new baiXe*[other.sucChuaBai]) {

        for (int i = 0; i < sucChuaBai; ++i)
            dsBai[i] = NULL;

        for (int i = 0; i < soBai; ++i)
            dsBai[i] = new baiXe(*other.dsBai[i]);
    }

    SystemInterface& operator=(const SystemInterface& other) {
        if (this != &other) {

            for (int i = 0; i < soBai; ++i)
                delete dsBai[i];

            delete[] dsBai;

            sucChuaBai = other.sucChuaBai;
            soBai = other.soBai;

            dsBai = new baiXe*[sucChuaBai];

            for (int i = 0; i < sucChuaBai; ++i)
                dsBai[i] = NULL;

            for (int i = 0; i < soBai; ++i)
                dsBai[i] = new baiXe(*other.dsBai[i]);
        }

        return *this;
    }

    void runMenu() {
        int chon;

        do {
            cout << "\n===== QUAN LY BAI DO XE =====\n";
            cout << "1. Tao bai do xe moi\n";
            cout << "2. Them xe vao bai do\n";
            cout << "3. Xoa mot bai do xe\n";
            cout << "4. Lay xe ra khoi bai do\n";
            cout << "5. Hien thi tat ca bai do xe\n";
            cout << "6. Hien thi xe theo bai cu the\n";
            cout << "7. Liet ke xe theo loai phuong tien\n";
            cout << "8. Tom tat phi do xe trung binh\n";
            cout << "9. Thoat\n";
            cout << "Chon: ";

            cin >> chon;

            switch (chon) {

            case 1: {
                int ma;
                char kt;

                cout << "Ma bai: ";
                cin >> ma;

                bool trung = false;

                for (int i = 0; i < soBai; ++i) {
                    if (dsBai[i]->layMa() == ma)
                        trung = true;
                }

                if (trung) {
                    cout << "Ma bai da ton tai!\n";
                    break;
                }

                cout << "Kich thuoc (S/M/L): ";
                cin >> kt;

                if (kt != 'S' && kt != 's' &&
                    kt != 'M' && kt != 'm' &&
                    kt != 'L' && kt != 'l') {

                    cout << "Kich thuoc khong hop le!\n";
                    break;
                }

                if (soBai == sucChuaBai)
                    moRongHeThong(sucChuaBai * 2);

                dsBai[soBai] = new baiXe(ma, kt);
                ++soBai;

                cout << "Da tao bai " << ma << "\n";
                break;
            }

            case 2: {
                int maBai, maXe, gio, tg;
                string loai;

                cout << "Ma bai muon them xe: ";
                cin >> maBai;

                int viTri = -1;

                for (int i = 0; i < soBai; ++i) {
                    if (dsBai[i]->layMa() == maBai)
                        viTri = i;
                }

                if (viTri == -1) {
                    cout << "Khong tim thay bai do!\n";
                    break;
                }

                cout << "Ma xe: ";
                cin >> maXe;

                cout << "Loai (Car/Motorcycle/Bicycle): ";
                cin >> loai;

                cout << "Gio vao (0-23): ";
                cin >> gio;

                cout << "Thoi luong (1-23): ";
                cin >> tg;

                if (gio < 0 || gio > 23 ||
                    tg < 1 || tg > 23 ||
                    (loai != "Car" &&
                     loai != "Motorcycle" &&
                     loai != "Bicycle")) {

                    cout << "Thong tin xe khong hop le!\n";
                    break;
                }

                phuongTien xe(maXe, loai, gio, tg);

                dsBai[viTri]->them(xe);

                cout << "Da them xe " << maXe << "\n";
                break;
            }

            case 3: {
                int ma;

                cout << "Ma bai can xoa: ";
                cin >> ma;

                int viTri = -1;

                for (int i = 0; i < soBai; ++i) {
                    if (dsBai[i]->layMa() == ma)
                        viTri = i;
                }

                if (viTri == -1) {
                    cout << "Khong tim thay bai do!\n";
                    break;
                }

                delete dsBai[viTri];
                dsBai[viTri] = NULL;

                for (int i = viTri; i < soBai - 1; ++i)
                    dsBai[i] = dsBai[i + 1];

                dsBai[soBai - 1] = NULL;
                --soBai;

                cout << "Da xoa bai " << ma << "\n";
                break;
            }

            case 4: {
                int maBai, maXe;

                cout << "Ma bai: ";
                cin >> maBai;

                cout << "Ma xe can lay ra: ";
                cin >> maXe;

                bool timThayBai = false;
                bool ok = false;

                for (int i = 0; i < soBai; ++i) {
                    if (dsBai[i]->layMa() == maBai) {
                        timThayBai = true;
                        ok = dsBai[i]->xoa(maXe);
                        break;
                    }
                }

                if (!timThayBai)
                    cout << "Khong tim thay bai do!\n";
                else
                    cout << (ok ? "Da lay xe ra\n" :
                             "Khong tim thay xe\n");

                break;
            }

            case 5:
                if (soBai == 0)
                    cout << "Chua co bai do nao!\n";

                for (int i = 0; i < soBai; ++i)
                    dsBai[i]->hienThi();

                break;

            case 6: {
                int ma;

                cout << "Ma bai: ";
                cin >> ma;

                bool ok = false;

                for (int i = 0; i < soBai; ++i) {
                    if (dsBai[i]->layMa() == ma) {
                        dsBai[i]->hienThi();
                        ok = true;
                        break;
                    }
                }

                if (!ok)
                    cout << "Khong tim thay bai do!\n";

                break;
            }

            case 7: {
                string loai;

                cout << "Loai xe (Car/Motorcycle/Bicycle): ";
                cin >> loai;

                if (loai != "Car" &&
                    loai != "Motorcycle" &&
                    loai != "Bicycle") {

                    cout << "Loai xe khong hop le!\n";
                    break;
                }

                bool co = false;

                for (int i = 0; i < soBai; ++i) {
                    cout << "Bai " << dsBai[i]->layMa() << ":\n";

                    int dem;
                    double tong;

                    if (dsBai[i]->coLoai(loai, dem, tong)) {
                        dsBai[i]->lietKeLoai(loai);
                        co = true;
                    }
                }

                if (!co)
                    cout << "Khong co xe thuoc loai nay!\n";

                break;
            }

            case 8: {
                string loai[3] = {
                    "Car", "Motorcycle", "Bicycle"
                };

                for (int t = 0; t < 3; ++t) {
                    int dem = 0;
                    double tong = 0;

                    for (int i = 0; i < soBai; ++i) {
                        int d;
                        double s;

                        dsBai[i]->coLoai(loai[t], d, s);

                        dem += d;
                        tong += s;
                    }

                    cout << loai[t] << ": ";

                    if (dem == 0)
                        cout << "khong co xe\n";
                    else
                        cout << dem << " xe | Phi trung binh: $"
                             << fixed << setprecision(2)
                             << tong / dem << "\n";
                }

                break;
            }

            case 9:
                cout << "Ket thuc chuong trinh.\n";
                break;

            default:
                cout << "Lua chon khong hop le!\n";
            }

        } while (chon != 9);
    }
};

int main() {
    SystemInterface sys;
    sys.runMenu();
    return 0;
}
