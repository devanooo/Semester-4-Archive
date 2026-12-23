/* Mohon untuk Mengisi identitas berikut sebelum mengerjakan
 Nama : Devano Trestanto
 NIM  : 24060124140149
 Lab  : D2
*/

#include <iostream>
using namespace std;

#define ll long long
#define vt vector
int main(){
    ll N, K;
    cin >> N >> K;
    ll T[N];
    for(ll i = 0; i <N;i++){
        cin >> T[i];
    }
    
    ll A[K];
    for(ll i = 0; i <K;i++){
        cin >> A[i];
    }
    ll B[K];
    for(ll i = 0; i <K;i++){
        cin >> B[i];
    }

    sort(T, T + N);

    ll ATMA = 0, ARTUNES = 0;

    for (ll i = 0; i < K; i++) {

        ll kiri = 0, kanan = N - 1, hasil = -1;
        while (kiri <= kanan) {
            ll tengah = (kiri + kanan) / 2;

            if (T[tengah] <= A[i]) {
                hasil = tengah;
                kiri = tengah + 1;
            } else {
                kanan = tengah - 1;
            }
        }
        ATMA += (hasil + 1);

        kiri = 0; kanan = N - 1; hasil = -1;
        while (kiri <= kanan) {
            ll tengah = (kiri + kanan) / 2;

            if (T[tengah] <= B[i]) {
                hasil = tengah;
                kiri = tengah + 1;
            } else {
                kanan = tengah - 1;
            }
        }
        ARTUNES += (hasil + 1);
    }
    
    if(ARTUNES > ATMA){
        cout << "ARTUNES" << endl << ARTUNES;
    }
    else{
        cout << "ATMA" << endl << ARTUNES;
    }

}
/*Gimana, Aman ?
Tinggalkan saran di sini : 

*/