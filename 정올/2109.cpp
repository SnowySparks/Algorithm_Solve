#include <iostream>
#include <cstring>
#include <algorithm>
#include <vector>
#include <queue>
using namespace std;
typedef pair<int ,int> pii;
#define f(a, b, c) for(int a=b; a<c; ++a)
#define MAXN 1'000
#define MAXM 10'000
#define INF 1'000'000'000
int n, m, x;
vector<pii> adj[MAXN + 1]; // 정방향 <nxt, cost>
vector<pii> radj[MAXN + 1];  // 역방향 <nxt, cost>
int gox[MAXN + 1]; // 각 위치 -> X로
int gobk[MAXN + 1]; // X -> 각 위치

void init() {
    cin >> n >> m >> x;
    int st, ed, cost;
    f(i, 0, m) {
        cin >> st >> ed >> cost;
        adj[st].push_back({ed, cost});
        radj[ed].push_back({st, cost});
    }
}

void dijk(int start_node, vector<pii> *gh, int *dist) {
    f(i, 1, n+1) dist[i] = INF;
    dist[start_node] = 0;

    priority_queue<pii> pq; // <-cost, node>
    pq.push({0, start_node});

    while (!pq.empty())
    {
        int cost = -pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if (cost > dist[node] ) continue;

        for (auto [nxt, weight] : gh[node]) {
            int nc = cost + weight;
            if (nc < dist[nxt]) {
                dist[nxt] = nc;
                pq.push({-nc, nxt});
            }
        }
    }
}

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);
    init();
    dijk(x, radj, gox);
    dijk(x, adj, gobk);

    int ans = 0;
    f(i, 1, n+1) {
        if (i == x) continue;
        if (gox[i] >= INF or gobk[i] >= INF) continue;
        ans = max(ans, gox[i] + gobk[i]);
    }
    cout << ans;
    return 0;
}