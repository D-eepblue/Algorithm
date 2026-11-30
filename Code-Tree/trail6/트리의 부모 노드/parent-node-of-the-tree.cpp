#include <iostream>
#include <vector>

using namespace std;

int n, from, to;
vector<int> adj[100005];
bool visited[100005];
int parent[100005];

void dfs(int node, int p){
    if(visited[node]) return;
    visited[node] = true;
    parent[node] = p;

    for(int child : adj[node]){
        dfs(child, node);
    }
}

int main() {
    cin >> n;
    for (int i = 0; i < n - 1; i++) {
        cin >> from >> to;
        adj[from].push_back(to);
        adj[to].push_back(from);
    }

    dfs(1, 1);

    for(int i = 2; i <= n; i ++){
        cout << parent[i] << "\n";
    }

    return 0;
}
