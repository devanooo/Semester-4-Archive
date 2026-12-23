#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int V = 6;

    // adjacency list
    vector<vector<int>> graph(V);
    graph[0].push_back(1);
    graph[0].push_back(2);
    graph[1].push_back(3);
    graph[1].push_back(4);
    graph[2].push_back(4);
    graph[3].push_back(5);
    graph[4].push_back(5);

    // heuristic
    vector<int> h = {7, 6, 2, 1, 4, 0};

    int start = 0;
    int goal = 5;
    // {heuristic, node}
    priority_queue<pair<int, int>,
                   vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    vector<bool> visited(V, false);

    pq.push({h[start], start});

    cout << "Urutan Greedy BFS:\n";

    while (!pq.empty()) {

        int u = pq.top().second;
        pq.pop();

        if (visited[u])
            continue;

        visited[u] = true;

        cout << u << " ";

        if (u == goal) {
            cout << "\nGoal ditemukan\n";
            break;
        }

        for (int i = 0; i < graph[u].size(); i++) {

            int v = graph[u][i];

            if (!visited[v]) {
                pq.push({h[v], v});
            }
        }
    }

    return 0;
}