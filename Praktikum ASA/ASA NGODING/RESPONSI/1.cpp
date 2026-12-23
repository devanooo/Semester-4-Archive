#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */   
    int N, M;
    
    cin >> N >> M;
    vector<int> A(N);
    int X;
    vector<bool> movable(M, false);
    
    for(int i = 0; i < N; i++){
        cin >> A[i];
    }
    
    for(int i = 0; i < M; i++){
        cin >> X;
        movable[X] = true;
    }
    
    vector<int> B(N);
    for(int i = 0; i < N; i++){
        B.push_back(A[i]);
    }
    sort(B.begin(), B.end());
    
    for(int i = 2; i <= N; i++){
        if(B[i] == B[i-1]){
            cout << "TIDAK";
            return 0;
        }   
    }
    
    int last = -1;
    
    for(int i=0;i<N;i++){
        if(movable[i] == false){
            if(A[i] <= last){
                cout << "TIDAK";
            }
            last = A[i];
        }
        else{
            cout << "YA";
        }
    }
    return 0;
}
