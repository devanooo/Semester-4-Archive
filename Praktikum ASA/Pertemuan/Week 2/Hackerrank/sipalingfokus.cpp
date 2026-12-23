#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


#define ll long long


int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */   
    ll N,T;
    cin >> N >> T;
    
    int d[50],f[100];
    for(int i =0; i < N; i++){
        cin >> d[i] >> f[i]; 
    }

    int totalfokus =0;
    int totalwaktu = 0;
    int m = 0;
    for(int i = 0; i<N;i++){
        for(int j = 0; j<N;j++){
            if(i==j){
                continue;
            }
            totalwaktu = d[i] + d[j];
            totalfokus = f[i] + f[j];

            if(d[i] < 5 && d[j]<5 && totalwaktu<=T){
                m = max(m,totalfokus);
            }

            for(int k =0; k<N;k++){
                if(k==j || d[k] >=5){
                    continue;
                }

                int wkt = totalwaktu + d[k];
                int fks = totalfokus + f[k];

                if(d[k] <5 && wkt <= T){
                    m = max(m,fks);
                }
            }


        }
    
    }
    cout << m;
    return 0;
}

/*N lagu, d menit, fokus boost f
T menit sebekum portal penilaian ditutup
tidak mau memutar lagu yang sama dua kali berturut turut
tidak suka lagu >= 5 menit*/