
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

const int MAX = 100;

int A[MAX][MAX];
int n = 0;

int parent[MAX];
int sz[MAX];

// Cau truc luu thong tin canh
struct Canh {
    int u, v, w;
};

// Ham so sanh trong so hai canh
bool SoSanh(Canh a, Canh b) {
    return a.w < b.w;
}

// Cau 2: Ham nhap do thi tu file Grap.txt
bool Nhap(const string& tenFile = "Grap.txt") {
    ifstream file(tenFile.c_str());

    if (!file.is_open()) {
        cout << "Loi: Khong mo duoc file "
             << tenFile << "!\n";
        return false;
    }

    if (!(file >> n) || n <= 0 || n > MAX) {
        cout << "Loi: So dinh khong hop le!\n";
        file.close();
        return false;
    }

    // Doc ma tran trong so
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (!(file >> A[i][j])) {
                cout << "Loi: Du lieu ma tran khong day du!\n";
                file.close();
                return false;
            }
        }
    }

    // Kiem tra ma tran doi xung
    for (int i = 0; i < n; i++) {
        if (A[i][i] != 0) {
            cout << "Loi: Duong cheo chinh phai bang 0!\n";
            file.close();
            return false;
        }

        for (int j = i + 1; j < n; j++) {
            if (A[i][j] != A[j][i]) {
                cout << "Loi: Ma tran khong doi xung!\n";
                file.close();
                return false;
            }
        }
    }

    file.close();

    cout << "Doc file thanh cong!\n";

    return true;
}

// Cau 3: Ham hien thi ma tran trong so
void HienThi() {
    cout << "\nMA TRAN TRONG SO CUA DO THI:\n";

    cout << "    ";

    for (int j = 0; j < n; j++) {
        cout << "V" << j + 1 << "\t";
    }

    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << "V" << i + 1 << "  ";

        for (int j = 0; j < n; j++) {
            cout << A[i][j] << "\t";
        }

        cout << endl;
    }
}

// Khoi tao cac tap hop DSU
void KhoiTaoDSU() {
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        sz[i] = 1;
    }
}

// Tim dai dien cua tap hop
int Find(int x) {
    if (parent[x] != x) {
        parent[x] = Find(parent[x]);
    }

    return parent[x];
}

// Gop hai tap hop
bool Union(int u, int v) {
    u = Find(u);
    v = Find(v);

    // Neu cung tap hop thi tao chu trinh
    if (u == v) {
        return false;
    }

    // Gop tap hop nho vao tap hop lon
    if (sz[u] < sz[v]) {
        swap(u, v);
    }

    parent[v] = u;
    sz[u] += sz[v];

    return true;
}

// Cau 4: Tim cay khung nho nhat bang Kruskal
void TimCayKhungNhoNhat() {
    vector<Canh> dsCanh;

    // Lay cac canh tu ma tran
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {

            if (A[i][j] != 0) {
                Canh e;

                e.u = i;
                e.v = j;
                e.w = A[i][j];

                dsCanh.push_back(e);
            }
        }
    }

    // Sap xep cac canh theo trong so tang dan
    sort(dsCanh.begin(), dsCanh.end(), SoSanh);

    // Khoi tao DSU
    KhoiTaoDSU();

    int dem = 0;
    long long tongTrongSo = 0;

    cout << "\nCAC CANH DUOC CHON TRONG CAY KHUNG NHO NHAT:\n";

    // Duyet danh sach cac canh
    for (int i = 0; i < (int)dsCanh.size(); i++) {

        Canh e = dsCanh[i];

        // Neu them canh khong tao chu trinh
        if (Union(e.u, e.v)) {

            cout << "V" << e.u + 1
                 << " - V" << e.v + 1
                 << " : " << e.w << endl;

            tongTrongSo += e.w;

            dem++;

            // Cay khung co n - 1 canh
            if (dem == n - 1) {
                break;
            }
        }
    }

    // Kiem tra ket qua
    if (dem == n - 1) {
        cout << "\nTong trong so cay khung nho nhat: "
             << tongTrongSo << endl;
    }
    else {
        cout << "\nDo thi khong lien thong, "
             << "khong ton tai cay khung!\n";
    }
}

// Cau 5: Ham main
int main() {

    // Goi ham nhap
    if (!Nhap()) {
        return 1;
    }

    // Goi ham hien thi
    HienThi();

    // Goi ham tim cay khung nho nhat
    TimCayKhungNhoNhat();

    return 0;
}

