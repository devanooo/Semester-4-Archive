/* Mohon untuk Mengisi identitas berikut sebelum mengerjakan
 Nama : Devano Trestanto
 NIM  : 24060124140149
 Lab  : D2
*/

#include <iostream>
using namespace std;

#define ll long long
int main() {
    ll Q;
    cin >> Q;
    
    while (Q--){
        ll A, B;
        cin >> A >> B;
        ll p = 0;

        while(A != B){
            if(A > B){
                ll k = A / B;
                p += k;
                
                A%=B;

                if(A == 0){
                    p--;
                    A = B;
                }
            }

            else{
                ll k = B / A;
                p += k;
                B %= A;

                if(B == 0){
                    p--;
                    B = A;
                }
            }

        }
        cout << p << " " << A << endl;

    }


    return 0;
}


/*Gimana, Aman ?
Tinggalkan saran di sini : 

*/