#include <iostream>
#include <vector>
#include <algorithm>
#include <cstring>
#include <queue>
#define f(a, b, c) for (int a=b; a<c; ++a)
using namespace std;
typedef pair<int ,int> pii;
const int N = 101;
const int INF = 1'000'000'000;
int n, m; // n : node, m : edges
int dist[N][N];
vector<int> adj[N];
int v[N]; // visit 여부, 0 : 미방문, 1이상 : 속하는 팀
vector<vector<int> > team_list;
void init() {
    cin >> n >> m;
    f(i, 1, n+1) {
        f(j, 1, n+1) {
            dist[i][j] = INF;
        }
        dist[i][i] = 0;
    }
    int u, v;
    f(e, 0, m) {
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        dist[u][v] = 1;
        dist[v][u] = 1;
    }

    f(mid, 1, n+1) {
        f(s, 1, n+1) {
            f(e, 1, n+1) {
                dist[s][e] = min(dist[s][e], dist[s][mid] + dist[mid][e]);
            }
        }
    }
}

void find_team() {
    int cnt = 0;
    queue<int> q;
    f(start_node, 1, n+1) {
        if (v[start_node]) continue;
        team_list.push_back(vector<int>());
        v[start_node] = ++cnt;
        q.push(start_node);
        team_list.back().push_back(start_node);
        while (!q.empty())
        {
            int node = q.front(); q.pop();
            for (int nxt : adj[node]) {
                if (v[nxt]) continue;
                v[nxt] = cnt;
                q.push(nxt);
                team_list.back().push_back(nxt);
            }
        }
    }
}

void ans() {
    cout << (int)(team_list.size()) << '\n';
    vector<int> ans_node_list;
    for (vector<int> &team_node : team_list) {
        int min_cost = INF;
        int ans_node = -1;
        for (int &node : team_node) {
            int max_dist = 0;
            for (int &other_node : team_node) {
                max_dist = max(max_dist, dist[node][other_node]);
            }
            if (min_cost > max_dist) {
                min_cost = max_dist;
                ans_node = node;
            }
        }
        ans_node_list.push_back(ans_node);
    }
    sort(ans_node_list.begin(), ans_node_list.end());
    for (int a : ans_node_list) cout << a << '\n';
}

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0); 
    // freopen("input.txt","r",stdin);
    init();
    find_team();
    ans();
    return 0;
}