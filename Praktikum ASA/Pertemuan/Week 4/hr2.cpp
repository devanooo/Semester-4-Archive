#include <iostream>

using namespace std;
#define ll long long



int main(){
    ll N,K;
    cin >> N >> K;

    vector<ll> T(N);
    for(int i = 0; i < N; i++){
        cin >> T[i];
    }   

    ll left = 0;
    ll right = 1e18;
    ll ans = right;
    while(left <= right){
        ll mid = left + (right - left) / 2;

        ll total = 0;

        for(int i = 0; i < N; i++){
            total += mid/T[i];
            
            if(total >= K){
                break;
            }
        }

        if(total >= K){
            ans = mid;
            right = mid - 1;
        }

        else{
            right = mid - 1;
        }
    }

    cout << ans;

}