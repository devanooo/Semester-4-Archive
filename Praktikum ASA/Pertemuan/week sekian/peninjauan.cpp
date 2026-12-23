#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <string>

/* Mohon untuk Mengisi identitas berikut sebelum mengerjakan
 Nama : Devano Trestanto
 NIM  : 24060124140149
 Lab  : D1
*/
using namespace std;

int N = 0,M = 0;
char soal[10][10];
bool visited[10][10];
string path[2000000];
int jmlpath=0;

string arah[] ={"D","L","R","U"};
int arahx[]= {1,0,0,-1};
int arahy[]= {0,-1,1,0};

bool valid(int x, int y){
    return x>= 0 && x<N && y >= 0 && y<M && soal[x][y] == 'O' && !visited[x][y]; 
}

void backtrack(int x, int y, string jalan){
    if(x==N-1 && y == M-1){
        path[jmlpath++] = jalan;
        return;
    }

    visited[x][y] = true;

    for(int i=0;i<4;i++){
        int newx = x + arahx[i];
        int newy = y + arahy[i];

        if(valid(newx,newy)){
            backtrack(newx,newy,jalan + arah[i]);
        }

    }
    
    visited[x][y] = false;
    
}
int main() {
    cin >> N >> M;

    for(int i = 0; i < N;i++){
        for(int j = 0; j < M;j++){
            cin >> soal[i][j];
        }
    }

    backtrack(0,0,"");

    if(jmlpath == 0){
        cout << "A";
    }

    else{
        sort(path, path+jmlpath);
        
        cout << jmlpath << endl;
        for(int i = 0; i <jmlpath; i++){
            cout << path[i]<<endl;
        }
    }
}
