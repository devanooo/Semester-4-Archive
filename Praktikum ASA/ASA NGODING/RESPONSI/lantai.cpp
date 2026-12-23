#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

#define ll long long

const ll MOD = 1000000007;

ll solve_F1(ll N){
    if(N<=2) return 1;
    if(N==3)return 2;
    vector<ll> dp = {1,1,1,2};

    for(ll i = 4; i <= N;i++){
        ll nilai_baru = (dp[(i-1)%4] + 
                        dp[(i-3)%4] + 
                        dp[(i-4)%4]) % MOD;
        dp[i % 4] = nilai_baru;
    }

    return dp[N%4];
}

int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */   
    
    ll N;
    cin >> N;
    ll ans = solve_F1(N);
    cout << ans;
    return 0;
}
