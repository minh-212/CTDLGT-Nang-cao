#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>

using namespace std;

#define MAX 100
#define INF 1000000000

// Câu 2: Hàm Nh?p ð? th? t? file Grap.txt, lýu vào ma tr?n A
void Nhap(int A[MAX][MAX], int &n, const char* filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Khong the mo file " << filename << endl;
        n = 0;
        return;
    }

    file >> n;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            file >> A[i][j];
        }
    }
    file.close();
}

// Câu 3: Hàm Hi?n Th? ð? th? v?a nh?p ra màn h?nh
void HienThi(int A[MAX][MAX], int n) {
    if (n == 0) {
        cout << "Do thi rong!" << endl;
        return;
    }

    cout << "So dinh cua do thi: " << n << endl;
    cout << "Ma tran trong so:" << endl;

    cout << setw(6) << " ";
    for (int j = 1; j <= n; j++) {
        cout << setw(4) << "V" << j;
    }
    cout << endl;

    for (int i = 1; i <= n; i++) {
        cout << setw(4) << "V" << i << " ";
        for (int j = 1; j <= n; j++) {
            cout << setw(5) << A[i][j];
        }
        cout << endl;
    }
}

// Câu 4: Hàm T?m Ðý?ng Ði ng?n nh?t t? ð?nh u ð?n ð?nh v (Dijkstra)
void TimDuongDi(int A[MAX][MAX], int n, int u, int v) {
    int dist[MAX];
    int parent[MAX];
    bool visited[MAX];

    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }

    dist[u] = 0;

    for (int step = 1; step <= n; step++) {
        int cur = -1;
        int minDist = INF;

        for (int i = 1; i <= n; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                cur = i;
            }
        }

        if (cur == -1 || cur == v) break;
        visited[cur] = true;

        for (int next = 1; next <= n; next++) {
            if (!visited[next] && A[cur][next] > 0) {
                if (dist[cur] + A[cur][next] < dist[next]) {
                    dist[next] = dist[cur] + A[cur][next];
                    parent[next] = cur;
                }
            }
        }
    }

    if (dist[v] == INF) {
        cout << "Khong ton tai duong di tu V" << u << " den V" << v << endl;
        return;
    }

    vector<int> path;
    for (int curr = v; curr != -1; curr = parent[curr]) {
        path.push_back(curr);
    }

    cout << "Duong di ngan nhat tu V" << u << " den V" << v << ": ";
    for (int i = (int)path.size() - 1; i >= 0; i--) {
        cout << "V" << path[i];
        if (i > 0) cout << " -> ";
    }
    cout << endl;
    cout << "Tong trong so ngan nhat: " << dist[v] << endl;
}

// Câu 5: Hàm main()
int main() {
    int A[MAX][MAX];
    int n = 0;

    // 1. Nh?p ð? th? t? file Grap.txt
    Nhap(A, n, "Grap.txt");

    // 2. Hi?n th? ð? th? ra màn h?nh
    HienThi(A, n);
    cout << "------------------------------------------" << endl;

    // 3. T?m ðý?ng ði ng?n nh?t t? V1 (1) ð?n V6 (6)
    TimDuongDi(A, n, 1, 6);

    return 0;
}
