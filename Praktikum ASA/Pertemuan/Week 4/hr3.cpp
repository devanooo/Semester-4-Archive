/* Mohon untuk Mengisi identitas berikut sebelum mengerjakan
 Nama : Devano Trestanto
 NIM  : 24060124140149
 Lab  : D1
*/


#include <iostream>
#include <vector>
using namespace std;

#define ll long long


//https://www.geeksforgeeks.org/dsa/merge-sort/

ll merge(vector<ll>& arr, int left, int mid, int right){
    int n1 = mid - left +1;
    int n2 = right - mid;

    vector<ll> L(n1), R(n2);

    for(int i = 0; i<n1;i++){
        L[i] = arr[left+i];
    }

    for(int j=0;j<n2;j++){
        R[j] = arr[mid + 1 + j];
    }

    int i = 0,j = 0, k = left;
    ll inv = 0;

    while(i <n1 && j <n2){
        if(L[i] <= R[j]){
            arr[k++] = L[i++];
        }
        else{
            arr[k++] = R[j++];
            inv += (n1 -i);
        }
    }

    while(i <n1){arr[k++] = L[i++];}
    while(i <n2){arr[k++] = R[i++];}

    return inv;
}


ll mergesort(vector<ll>& arr, int left, int right){
    ll inv = 0;

    if(left < right){
        int mid = left + (right - left)/2;

        inv += mergesort(arr, left, mid);
        inv += mergesort(arr, mid + 1, right);
        inv += merge(arr, left, mid, right);
    }

    return inv;
}

int main(){
    ll N, M ,C;
    cin >> N >> M >> C;
    vector<ll> A(N);
    vector<ll> k(M);

    for(int i = 0; i<N;i++){
        cin >> A[i];
    }
    for(int i = 0; i<M;i++){
        cin >> k[i];
    }
    
    vector<ll> copy = A;

    cout << mergesort(copy,0,N-1)<<endl;

    for(int a = 0; a < M; a++){
        for(int i = 0; i < N; i++){
            A[i] = (A[i] + k[a]) % C;
        }
        copy = A;

        cout << mergesort(copy, 0, N-1) << endl;
    }   
    



    
}