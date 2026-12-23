/* Mohon untuk Mengisi identitas berikut sebelum mengerjakan
 Nama : Devano Trestanto
 NIM  : 24060124140149
 Lab  : D1
*/
#include <iostream>
#include <vector>

using namespace std;

#define vt vector
void solve(int grup, int j, int K,int awal, int sisa, const vt<int>&A){
    if(grup == K){
        return;
    }

    int uk = awal;
    if(grup <= sisa){
        uk = awal + 1;
    }

    j += uk;

    cout << A[j-1] + 1;

    if(grup < K-1){
        cout << " ";
    }

    solve(grup+1, j, K, awal, sisa , A);
}

int main() {
    int N,K;
    vt<int> A(N);
    int awal, sisa;      
    
    cin >> N >> K;
    for(int i = 0; i<N; i++){
        cin >> A[i];
    }

    awal = N / K;
    sisa = N % K;
    
    solve(1,0,K,awal,sisa,A);
    
    return 0;
}


/*Gimana, Aman ?
Tinggalkan saran di sini : 

*/