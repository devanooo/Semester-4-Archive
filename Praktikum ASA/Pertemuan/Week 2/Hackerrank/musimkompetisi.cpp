/* Mohon untuk Mengisi identitas berikut sebelum mengerjakan
 Nama : Devano Trestanto
 NIM  : 24060124140149
 Lab  : D1
*/

#include <iostream>
#include <vector>
using namespace std;


int main() {
    long long N;
    cin >> N;
    long long A[N];
    long long L = 0;
    long long R = N - 1;

    for(long long i = 0; i < N; i++){
        cin >> A[i];
    }

    long long res = A[0];
 
      for(long long i = 0; i < N; i++) {
        long long currSum = 0;
        for(long long j = i; j < N; j++) {
            currSum = currSum + A[j];
            if(currSum > res){
                L = i;
                R = j;
            }
            res = max(res, currSum);
        }
    }
    
    

    cout << res << endl;
    cout << L + 1 << " "<< R + 1;

    return 0;
}


/*Gimana, Aman ?
Tinggalkan saran di sini : 

*/