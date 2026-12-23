#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


#define ll long long

ll dfs(int u, vector<ll> V, vector<vector<int>> child, vector<ll> dp){
    dp[u] = V[u];

    for(int v : child[u]){
        dp[u] = max(dp[u], V[u] + dfs(v, V, child, dp));
    }

    return dp[u];
}

int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */   
    int N, S, P;
    cin >> N >> S >> P;

    vector<ll> V(N + 1);
    for(int i = 1; i <= N; i++){
        cin >> V[i];
    }

    vector<string> nama(P + 1);
    vector<int> root(P + 1);

    for(int i = 1; i <= P; i++){
        cin >> nama[i] >> root[i];
    }

    vector<vector<int>> child(N + 1);

    for(int i = 1; i <= N - P; i++){
        int J, K;
        cin >> J >> K;
        child[J].push_back(K);
    }

    string bestName = "";
    ll bestValue = -1;

    vector<ll> dp(N + 1, 0);

    for(int i = 1; i <= P; i++){
        ll currentScore = dfs(root[i], V, child, dp);

        if(currentScore > bestValue){
            bestValue = currentScore;
            bestName = nama[i];
        }
    }

    cout << bestName << endl;
    cout << bestValue << endl;;

    return 0;
}
