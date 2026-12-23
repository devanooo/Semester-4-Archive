#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

#define vt vector

int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */  
    
    int R,C,D;
    int maxsuhu =- 1;
    
    cin >> R >> C >>D;
    vt<vt<int>> T(R, vt<int>(C));

    for(int i = 0;i < R; i++){
        for(int j =0;j<C;j++){
        cin >> T[i][j];
        }
    }
    for(int i = 0;i <= R-3; i++){
        for(int j =0;j<=C-3;j++){
            
            int x = T[i][j];
            int y = T[i][j]; 
            int total = 0;

            for(int k = i; k< i+3;k++){
                for(int l=j; l<j+3;l++){
                    x = max(x, T[k][l]);
                    y = min(y, T[k][l]);
                    total += T[k][l];
                }
            }

            if(x-y>= D){
                maxsuhu = max(maxsuhu,total);
            }
        }
    }

    cout << maxsuhu;
        return 0;
}
