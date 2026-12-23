/* Mohon untuk Mengisi identitas berikut sebelum mengerjakan
 Nama : Devano Trestanto
 NIM  : 24060124140149
 Lab  : D1
*/

#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;

#define ll long long
#define vt vector



bool isprime(ll x){
    if(x <= 1){
        return false;
    }
    for(ll i = 2; i*i <=x;i++){
        if(x % i == 0){
            return false;
        }
    }
    return true;
}

bool solve(double a[], int n, double target){
    if(n == 1){
        return abs(a[0] - target) < 1e-6;
    }

    
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(i == j) continue;

            double next[5];
            int index = 0;

            for(int k = 0; k < n; k++){
                if(k != i && k != j){
                    next[index++] = a[k];
                }
            }
            
           
            next[index] = a[i] + a[j];
            if(solve(next, n-1, target)) return true;

            next[index] = a[i] - a[j];
            if(solve(next, n-1, target)) return true;
            
           
            next[index] = a[i] * a[j];
            if(solve(next, n-1, target)) return true;
            
            if(a[j] > -9999){
                next[index] = a[i] / a[j];
                if(solve(next, n-1, target)) return true;
            }
        }
    }
    return false;
}

int main() {
    ll Q,K;
    cin >> Q>>K;
    
    while (Q--){
        ll A,B,C,D,T;

        cin >> A >> B>>C>>D >> T;
        double arr[4];
        arr[0] = A;
        arr[1] = B;
        arr[2] = C;
        arr[3] = D;

        bool x = solve(arr, 4, T);

        ll sum = A + B+ C + D;

        if(isprime(sum) && K>0){
            x = !x;
            K--;
        }

        if(x){
            cout << "YA" << endl;
        }
        else cout << "TIDAK" << endl;
    }
    

    
    
    


    
    return 0;
}


/*Gimana, Aman ?
Tinggalkan saran di sini : 

*/