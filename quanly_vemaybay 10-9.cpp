#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

struct VeMayBay {
    int maVe;
    string noiKhoiHanh;
    string noiDen;
    double giaVe;
};

void nhapMang(VeMayBay a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "\n--- Nhap ve may bay thu " << i + 1 << " ---\n";
        cout << "Ma ve        : ";
        cin >> a[i].maVe;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Noi khoi hanh: ";
        getline(cin, a[i].noiKhoiHanh);
        cout << "Noi den      : ";
        getline(cin, a[i].noiDen);
        cout << "Gia ve       : ";
        cin >> a[i].giaVe;
    }
}

void xuatMang(const VeMayBay a[], int n) {
    cout << "\n" << left
         << setw(6)  << "STT"
         << setw(10) << "Ma ve"
         << setw(22) << "Noi khoi hanh"
         << setw(22) << "Noi den"
         << setw(12) << "Gia ve" << "\n";
    cout << string(72, '-') << "\n";
    for (int i = 0; i < n; i++) {
        cout << setw(6)  << i + 1
             << setw(10) << a[i].maVe
             << setw(22) << a[i].noiKhoiHanh
             << setw(22) << a[i].noiDen
             << setw(12) << a[i].giaVe << "\n";
    }
}

void quickSort(VeMayBay a[], int left, int right) {
    if (left >= right) return;

    double pivot = a[(left + right) / 2].giaVe;
    int i = left, j = right;

    while (i <= j) {
        while (a[i].giaVe < pivot) i++;
        while (a[j].giaVe > pivot) j--;
        if (i <= j) {
            VeMayBay tmp = a[i];
            a[i] = a[j];
            a[j] = tmp;
            i++;
            j--;
        }
    }
    quickSort(a, left, j);
    quickSort(a, i, right);
}

void timKiemGia(const VeMayBay a[], int n, double X) {
    int low = 0, high = n - 1, first = -1;

    while (low <= high) {
        int mid = (low + high) / 2;
        if (a[mid].giaVe == X) {
            first = mid;
            high = mid - 1;
        } else if (a[mid].giaVe < X) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    if (first == -1) {
        cout << "\nKhong tim thay ve may bay nao co gia ve = " << X << ".\n";
        return;
    }

    int last = first;
    while (last + 1 < n && a[last + 1].giaVe == X) last++;

    cout << "\nCac ve may bay co gia ve = " << X << ":";
    xuatMang(a + first, last - first + 1);
}

int main() {
    int n;
    do {
        cout << "Nhap so luong ve may bay n: ";
        cin >> n;
    } while (n <= 0);

    VeMayBay* a = new VeMayBay[n];

    nhapMang(a, n);
    cout << "\n===== DANH SACH VE MAY BAY VUA NHAP =====";
    xuatMang(a, n);

    quickSort(a, 0, n - 1);
    cout << "\n===== DANH SACH SAU KHI SAP XEP TANG DAN THEO GIA VE =====";
    xuatMang(a, n);

    double X;
    cout << "\nNhap gia ve X can tim: ";
    cin >> X;
    timKiemGia(a, n, X);

    delete[] a;
    return 0;
}
