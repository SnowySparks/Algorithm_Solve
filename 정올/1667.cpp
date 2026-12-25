#include <iostream>
#include <cstring>
#include <algorithm>
#include <vector>
#include <queue>
using namespace std;
const int N = 1'001;
int n, m;
const int inf = 2'000'000'007;
typedef pair<int ,int> pii;
int dist[N];
int path[N];
vector<pii> adj[N]; // cost, nxt

void reset() {
    for (int i = 1; i <= n; ++i) {
        dist[i] = inf;
    }
    dist[1] = 0;
}

void init() {
    cin >> n >> m;
    reset();
    int a, b, t;
    for (int i = 1 ; i <= m; ++i) {
        cin >> a >> b >> t;
        adj[a].push_back({t, b});
        adj[b].push_back({t, a});
    }
}

priority_queue<pii> pq; // -cost, node 순서
//b_path : 해당 간선은 블락
int dijkstra(int start = 1,int end = n, const pair<int ,int> b_path = {-1, -1}, bool setPath = true) {
    reset();
    pq.push({0, start});
    while (!pq.empty())
    {
        int cost = -pq.top().first, node =pq.top().second;
        pq.pop();
        for (auto &[add_cost, nxt] : adj[node]) {
            int nxt_cost = cost + add_cost;
            if (b_path.first == node && b_path.second == nxt || b_path.first == nxt && b_path.second == node) continue;
            if (dist[nxt] <= nxt_cost) continue;
            if (setPath) {
                path[nxt] = node;
            }
            dist[nxt] = nxt_cost;
            pq.push({-nxt_cost, nxt});
        }
    }
    return (dist[end] == inf ? -1 : dist[end]);
}

int first_dijk() {
    return dijkstra();
}

int max_dijk() {
    int maxAns = -1;
    priority_queue<pii> pq;
    for (int i = n; i != 1; i = path[i]) {
        int res = dijkstra(1, n, make_pair(i, path[i]),false);
        if (res != -1) maxAns = max(maxAns, res);
    }
    return maxAns;
}

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt", "r", stdin);
    init();

    int min_cost = first_dijk();
    int maxAns = max_dijk();
    if ((int) adj[1].size() == 1 || (int) adj[n].size() == 1) {
        cout << -1;
        return 0;
    }

    if (maxAns == -1 ) cout << -1;
    else cout << (maxAns - min_cost);
    return 0;
}