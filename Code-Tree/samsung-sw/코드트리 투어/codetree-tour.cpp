#include<iostream>
#include<queue>
#include<vector>

using namespace std;
using pii = pair<int, int>;

#define BUILD    100
#define ADD        200
#define REMOVE    300
#define SELL    400
#define CHANGE    500

constexpr int INF = 2111111111;
constexpr int MAX_N = 2005;
constexpr int MAX_M = 10005;

struct PkgInfo {
    int revenue;
    int dest;
    bool is_valid = false;
}pkgInfo[30005];

struct PkgItem {
    int earn, id;

    bool operator<(const PkgItem& r) const {
        if (earn == r.earn) return id > r.id;
        return earn < r.earn;
    }
};

struct pqItem {
    int node;
    int cost;

    bool operator<(const pqItem& r) const {
        return cost > r.cost;
    }
};

int N, M;

int dist[MAX_N];
int weight[MAX_N][MAX_N];
vector<int> adj[MAX_N];
priority_queue<PkgItem> pkgQue;

void dijkstra(int src) {
    priority_queue<pqItem> pq;
    
    for (int i = 0; i < N; i++) dist[i] = INF;
    dist[src] = 0;
    pq.push(pqItem{ src, 0 });

    while (!pq.empty()) {
        pqItem top = pq.top();
        pq.pop();

        if (dist[top.node] != top.cost) continue;

        for (int next : adj[top.node]) {
            // 길이 없는 경우
            if (weight[top.node][next] == INF) continue;
            
            int ncost = top.cost + weight[top.node][next];

            if (dist[next] > ncost) {
                dist[next] = ncost;
                pq.push(pqItem{ next, ncost });
            }
        }
    }

    for (int id = 1; id <= 30000; id++) {
        PkgInfo& pkg = pkgInfo[id];

        // 삭제되거나 유효하지 않는 상품은 Pass
        if (pkg.is_valid == false) continue;

        // 이동이 불가한 경우는 Pass
        if (dist[pkg.dest] == INF) continue;

        int earn = pkg.revenue - dist[pkg.dest];

        // 수익이 비용보다 적은 경우는 Pass
        if (earn < 0) continue;

        pkgQue.push(PkgItem{earn, id});
    }
}

void build() {
    cin >> N >> M;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            weight[i][j] = INF;
        }
    }

    // 간선 정보 추가
    int v, u, w;

    for (int i = 0; i < M; i++) {
        cin >> v >> u >> w;
        // 출발지와 목적지가 같은 간선은 Pass
        if (v == u) continue;
        
        if (weight[v][u] != INF) {
            // 동일한 간선이 주어진 경우 최소값으로만 갱신
            if (weight[v][u] > w) {
                weight[v][u] = w;
                weight[u][v] = w;
            }
        }
        else { // 최초로 추가
            weight[v][u] = w;
            weight[u][v] = w;
            adj[v].push_back(u);
            adj[u].push_back(v);
        }
    }

    dijkstra(0);
}

void add() {
    int id, rev, dest;
    cin >> id >> rev >> dest;
    pkgInfo[id].revenue = rev;
    pkgInfo[id].dest = dest;
    pkgInfo[id].is_valid = true;

    // 이동이 불가한 경우 경우는 Pass
    if (dist[dest] == INF) return;

    // 수익이 비용보다 적은 경우
    int earn = rev - dist[dest];
    if (earn < 0) return;

    pkgQue.push(PkgItem{ earn, id });
}

void remove() {
    int id;
    cin >> id;
    pkgInfo[id].is_valid = false;
}

void sell() {
    int ret = -1;

    while (!pkgQue.empty()) {
        PkgItem top = pkgQue.top();
        pkgQue.pop();

        // 유효하지 않는 item은 pass
        if (!pkgInfo[top.id].is_valid) continue;
        if (pkgInfo[top.id].revenue - dist[pkgInfo[top.id].dest] != top.earn) {
            continue;
        }

        ret = top.id;
        pkgInfo[top.id].is_valid = false;
        break;
    }

    cout << ret << "\n";
}

void change() {
    int s;
    cin >> s;
    pkgQue = {};
    dijkstra(s);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int Q, CMD; cin >> Q;

    for (int q = 1; q <= Q; q++) {
        cin >> CMD;
        switch (CMD) {
        case BUILD:    build();    break;
        case ADD:    add();        break;
        case REMOVE:remove();    break;
        case SELL:    sell();        break;
        case CHANGE:change();    break;
        }
    }

    return 0;
}