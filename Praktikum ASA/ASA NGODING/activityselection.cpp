#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

#define vt vector

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N; cin >> N;
    vector<pair<int,int>> activity;

    for(int i = 0; i <N; i++){
        int s,e;
        cin >> s >> e;
        activity.push_back({e,s});
    }
    sort(activity.begin(),activity.end());
    
    int endingsekarang = -1;
    int aktivitasdiambil = 0;
    for(int i = 0; i < N; i++){
        int mulai = activity[i].second;
        int akhir = activity[i].first;

        if(mulai >= endingsekarang){
            endingsekarang = akhir;
            aktivitasdiambil++;
        }
    }

    cout << aktivitasdiambil <<endl;
    




}