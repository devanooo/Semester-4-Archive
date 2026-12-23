#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

#define ll long long

int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */   
    ll N, M;
    
    cin >> N >> M;
    vector<ll> A(N);
    ll X;
    vector<bool> movable(N, false);
    
    for(ll i = 0; i < N; i++){
        cin >> A[i];
    }
    
    for(ll i = 0; i < M; i++){
        cin >> X;
        X--; // input posisi biasanya 1-based
        if(X >= 0 && X < N)
            movable[X] = true;
    }
    
    vector<ll> B = A;
    
    sort(B.begin(), B.end());
    
    for(ll i = 1; i < N; i++){
        if(B[i] == B[i-1]){
            cout << "TIDAK";
            return 0;
        }   
    }
    
    ll last = -(1LL << 60);
    
    for(int i=0;i<N;i++){
        if(movable[i] == false){
            if(A[i] <= last){
                cout << "TIDAK";
                return 0;
            }
            last = A[i];
        }
    }
    cout << "YA";
    return 0;
}
