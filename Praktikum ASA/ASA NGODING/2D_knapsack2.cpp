#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int N, W;
int weight[35], value[35];

float bounds(int level, int kapasitassekarang, int valuesekarang){
    int bound = valuesekarang;
    int totalw = kapasitassekarang;
    if(kapasitassekarang >= W) return 0;
    else{
        for(int i = level + 1; i < N; i++){
            if(weight[i] + totalw < W){
                bound += value[i];
                totalw += weight[i];
            }
            else{
                bound = (W - totalw) * (float)(value[i]/weight[i]);
            }
        }
        return bound;
    }
}


void knapsack(){
    int bestvalue = 0;

    int level[35], totalberat[35],totalvalue[35];
    float bound[35];

    int idx = 0;

    level[idx] = -1;
    totalberat[idx] = 0;
    totalvalue[idx] = 0;
    bound[idx] = bounds(level[idx], totalberat[idx], totalvalue[idx]);

    queue<int> q;
    q.push(idx);

    while(!q.empty()){
        int i = q.front(); q.pop();

        level[idx + 1] = level[i] + 1;
        totalberat[idx + 1] += weight[i+1];
        
    }

}
int main(){

}