#include <iostream>
#include <cstring>
#include <queue>
#include <algorithm>
#include <vector>
#include <cmath>
const int MAXN = 3001;
#define INF 1'000'000'000
using namespace std;
typedef pair<int , int> pii;
struct Edge {
    int a, b, l;
};
int N, M, K; // 1 ~ N, N+1 ~ N + M
bool isShop[MAXN];
vector<pii> gh[MAXN]; //[nxt, cost]
int dist[MAXN];
vector<Edge> edges;

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);
    priority_queue<pii > pq; // {-cost, city}
    //init
    cin >> N >> M >> K;
    int a, b; int c;
    for (int i = 1; i <= N; ++i) dist[i] = INF;
    
    for (int i = 1; i <= M; ++i) {
        cin >> a >> b >> c;
        gh[a].push_back({b, c});
        gh[b].push_back({a, c});
        edges.push_back({a, b, c});
    }
    for (int i = 1; i <= K; ++i) {
        int k; cin >> k;
        isShop[k] = true;
        dist[k] = 0;
        pq.push({0, k});
    }

    //dijk
    while (!pq.empty())
    {
        int nowCost = -pq.top().first;
        int nowCity = pq.top().second;
        pq.pop();

        if (nowCost > dist[nowCity]) continue;

        for (auto &[nxt, cost] : gh[nowCity]) {
            int newCost = cost + nowCost;
            if (dist[nxt] <= newCost) {
                continue;
            }
            dist[nxt] = newCost;
            pq.push({-newCost, nxt});

        }
    }
    int ans = -1;
    for (Edge &e : edges) {
        ans = max(ans, (dist[e.a] + dist[e.b] + e.l));
    }
    cout << (ans + 1) / 2;
    return 0;
}