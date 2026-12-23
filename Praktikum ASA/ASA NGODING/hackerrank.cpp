#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

#define vt vector

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N; cin >> N;
    vector<pair<int,pair<int,int>>> activity;
    vector<pair<int,pair<int,int>>> activitydisimpan;

    for(int i = 0; i <N; i++){
        int s,e;
        cin >> s >> e;
        activity.push_back({e,{s,i}});
    }
    sort(activity.begin(),activity.end());
    
    int endingsekarang = -1;
    int aktivitasdiambil = 0;
    for(int i = 0; i < N; i++){
        int mulai = activity[i].second.first;
        int akhir = activity[i].first;

        if(mulai >= endingsekarang){
            endingsekarang = akhir;
            aktivitasdiambil++;
            activitydisimpan.push_back(activity[i]);
        }
    }

    
    for(int j = 0; j < aktivitasdiambil; j++){
        
        cout << aktivitasdiambil <<endl;
    }



}