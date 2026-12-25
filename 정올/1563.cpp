#include <iostream>
#include <vector>
#include <cstring>
using namespace std;
const int N = 1'001;
const int INF = 1'000'000'007;
typedef pair<int,int> pii; // nxt, cost
int n, r;
vector<pii> adj[N];
int dp[N];
bool isLeaf[N];

void init() {
    memset(isLeaf, 0, sizeof(isLeaf));
    for (int i = 1; i < N; ++i) {
        adj[i].clear();
        dp[i] = INF;
    }
    int u, v, w;
    for (int i = 1; i < n; ++i) {
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    dp[r] = 0;
}

void findLeaf(int node, int pnode) {
    int cnt = 0;
    for (pii &edge : adj[node]) {
        int child = edge.first;
        if (child == pnode) continue;
        findLeaf(child, node);
        ++cnt;
    }
    if (cnt == 0) isLeaf[node] = true;
}

void dfs(int node, int pnode) {
    if (isLeaf[node]) {
        return;
    }
    dp[node] = 0;
    int totalCost = 0;
    for (pii &edge : adj[node]) {
        int child = edge.first;
        int cost = edge.second;
        if (child == pnode) continue;
        dfs(child, node);
        dp[node] += min(cost, dp[child]);
    }
}

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);
    while (true)
    {
        cin >> n >> r;
        if (n == 0 && r == 0) break;
        init();
        findLeaf(r, -1);
        dfs(r, -1);
        cout << dp[r] << '\n';
    }
    
    return 0;
}