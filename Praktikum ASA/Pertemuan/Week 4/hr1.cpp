/* Mohon untuk Mengisi identitas berikut sebelum mengerjakan
 Nama : Devano Trestanto
 NIM  : 24060124140149
 Lab  : D1
*/

#include <iostream>

using namespace std;

#define ll long long
int main(){
    ll N,K;
    cin >> N >> K;

    ll T[N];
    for(int i = 0; i < N; i++){
        cin >> T[i];
    }   

    int target, t;

    for(int i = 1; i < 10^18; i++){
        target = K;
        for(int i = 0; i<N; i++){
            target -= t/T[i];
        }
        if (target == 0){
            cout << t;
            break;
        }

    }
    /*waktu yang dibutuhkan untuk k waktu keluar*/
}



/*Σ (t / Ti). > Target*/