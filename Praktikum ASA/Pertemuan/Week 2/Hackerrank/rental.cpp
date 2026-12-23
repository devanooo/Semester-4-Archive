#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

#define ll long long
#define vt vector

int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */   
    ll N, M ,X;
    cin >> N >> M >> X;
    vt<int>P(N),V(N),C(N);

    for(int i=0;i < N; i++){
        cin >> P[i] >> V[i] >> C[i];
    }

    ll minharga = 1000000;
    
    for(int mask = 0; mask < (1<<N);mask++){
        ll kapasitas = 0, kenyamanan = 0, harga = 0;
        
        for(int j = 0 ; j<N;j++){
            if(mask & (1<<j)){
            kapasitas += P[j];
            kenyamanan += V[j];
            harga += C[j];
         }
        }

        if(kapasitas >= M && kenyamanan >= X){
            minharga = min(minharga, harga);
        }

    }

    cout << minharga;
    return 0;
}

/*https://www.geeksforgeeks.org/cpp/bitmasking-in-cpp/*/
/*N buah mobil
    Pi kapasitas Vi skor kenyamanan Ci harga sewa
    membawa rombongan M orang
    total skor kenyamanan dari mobil setidaknya X
    cari kombinasi mobil mana aja yang harus disewa sehingga paling murah
    */