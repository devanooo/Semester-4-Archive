#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

#define ll long long

#define MAX 1000000

int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */   
    vector<bool> isPrime(MAX+1,true);
    isPrime[0] = false;
    isPrime[1] = false;

    for(ll i = 2; i*i <= MAX;i++){
        if(isPrime[i]){
            for(ll j = i*i; j <= MAX; j+= i){
                isPrime[j] = false;
            }
        }
    }

    vector<bool> isComposite(MAX + 1);
    for(int i = 1; i <= MAX; i++){
        isComposite[i] = not isPrime[i];
    }

    //prefix sum
    vector<ll> pref(MAX+1,0);


    for(int i = 1; i <= MAX; i++){
        pref[i] = pref[i - 1];
        if(i > 100 && isComposite[i]){
            pref[i]++;
        }
    }

    ll Q;
    cin >> Q;

    if(Q == 1){
        ll L,R;
        cin >> L >> R;
        cout << pref[R] - pref[L-1] << '\n';

        for(ll x = L; x <= R; x++){
            if(x > 100 && isComposite[x]){
                cout << x << endl;
            }
        }
    }
    else{
        for(int i = 1; i<=Q;i++){
            int L,R;
            cin >> L >> R;
            cout << pref[R] - pref[L-1] << '\n';
        }
    }

    return 0;
}
