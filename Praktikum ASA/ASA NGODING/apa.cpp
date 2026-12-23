#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <queue>
using namespace std;

const int MAX = 100;

int N, C; 
int W[10000], E[10000];

float hitungBound(int level, int w, int p) {
    if (w >= C) return 0;

    float bound = p;
    int totalW = w;

    for (int i = level + 1; i < n; i++) {
        if (totalW + W[i] <= C) {
            totalW += W[i];
            bound += E[i];
        } else {
            bound += (C - totalW) * ((float)E[i] / W[i]);
            break;
        }
    }
    return bound;
}

int knapsackBnB() {
    // queue simpan index node
    queue<int> q;

    int level[MAX], berat[MAX], nilai[MAX];
    float bound[MAX];

    int idx = 0;

    // root node
    level[idx] = -1;
    berat[idx] = 0;
    nilai[idx] = 0;
    bound[idx] = hitungBound(-1, 0, 0);

    q.push(idx);

    int maxProfit = 0;

    while (!q.empty()) {
        int i = q.front(); q.pop();

        if (level[i] == n - 1) continue;

        int next = level[i] + 1;

        // ===== ambil barang =====
        int w1 = berat[i] + W[next];
        int p1 = nilai[i] + E[next];

        if (w1 <= W && p1 > maxProfit) {
            maxProfit = p1;
        }
        float b1 = hitungBound(next, w1, p1);
        if (b1 > maxProfit) {
            idx++;
            level[idx] = next;
            berat[idx] = w1;
            nilai[idx] = p1;
            bound[idx] = b1;
            q.push(idx);
        }

        // ===== tidak ambil =====
        float b2 = hitungBound(next, berat[i], nilai[i]);

        if (b2 > maxProfit) {
            idx++;
            level[idx] = next;
            berat[idx] = berat[i];
            nilai[idx] = nilai[i];
            bound[idx] = b2;
            q.push(idx);
        }
    }

    return maxProfit;
}


int main() {
    cin >> N >> C;
    // C = kapasitas Tas
    // N = Jumlah Batu potensial
    // W = bobot
    // E = Nilai Estetika
    for(int i = 0; i < N; i++){
        cin >> W[i] >> E[i];
    }
    
    cout << knapsackBnB();
}
