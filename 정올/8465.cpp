#include <iostream>
#include <cstring>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
using namespace std;
#define MAXN 10001
static int n, m;
static int cnt = 0, scc_cnt = 0;
const static int MOD = 1'000'000'000;
const static int INF = 1'000'000'007; // INF
int node_order[MAXN];
int scc[MAXN];
vector<int> adj[MAXN];
vector<vector<int> > dag;
vector<vector<int> > sccNodes;
vector<int> dp, indegree;

stack<int> st;
void init();
int dfs(int node);
void make_dag();
void simulation();

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt", "r", stdin);
    init();
    make_dag();
    simulation();

    return 0;
}

void init() {
    cin >> n >> m;
    int fr, to;
    for (int i = 0; i < m; ++i) {
        cin >> fr >> to;
        adj[fr].push_back(to);
    }
    sccNodes.push_back(vector<int>());
    for (int i = 1; i <= n; ++i) {
        if (node_order[i] == 0) dfs(i);
    }

    // cout << "scc_cnt : " << scc_cnt << '\n';
    // for (int i = 1; i <= scc_cnt; ++i) {
    //         for (int node : sccNodes[i]) {
    //             cout << node << ' ';
    //         }
    //         cout << " ---- " << i << '\n';
    // }
    dag.resize((size_t)(scc_cnt + 1));
    dp.resize((size_t)(scc_cnt + 1), 0);
    indegree.resize((size_t)(scc_cnt + 1), 0);
}

int dfs(int node) {
    st.push(node);
    node_order[node] = ++cnt;
    int parent = cnt;

    for (int nxt : adj[node]) {
        if (node_order[nxt] == 0) parent = min(parent, dfs(nxt));
        else if (scc[nxt] == 0) parent = min(parent, node_order[nxt]);
    }

    if (node_order[node] == parent) {
        ++scc_cnt;
        vector<int> sccNode;
        while (1)
        {
            int st_top = st.top();
            st.pop();
            scc[st_top] = scc_cnt;
            sccNode.push_back(st_top);
            if (st_top == node) break;
        }
        sccNodes.push_back(sccNode);
    }
    return parent;
}

void make_dag() {
    vector<int> visited(scc_cnt+1, -1);

    for (int s = 1; s <= scc_cnt; ++s)  {
        for (int u : sccNodes[s]) {
            for (int v : adj[u]) {
                int t = scc[v];
                if (t == s) continue;
                visited[t] = s;
                dag[s].push_back(t);
            }
        }
    }

    for (int s = 1; s <= scc_cnt; ++s) {
        for (int u : dag[s]) {
            indegree[u]++;
        }
    }
}

void simulation() {
    int start = scc[1];
    int dest = scc[2];

    vector<bool> reachable(scc_cnt + 1, false);
    vector<bool> infinite(scc_cnt + 1, false);
    vector<bool> cyclic(scc_cnt + 1, false);

    // SCC 사이클 여부 확인
    for (int s = 1; s <= scc_cnt; ++s) {
        if (sccNodes[s].size() > 1) {
            cyclic[s] = true;
        }

        if (cyclic[s]) continue;
        for (int u : sccNodes[s]) {
            for (int v : adj[u]) {
                if (u == v) {
                    cyclic[s] = true;
                }
            }
        }
    }

    // 위상 정렬
    queue<int> q;

    for (int s = 1; s <= scc_cnt; ++s) {
        if (indegree[s] == 0) {
            q.push(s);
        }
    }

    dp[start] = 1;
    reachable[start] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (reachable[u] && cyclic[u]) {
            infinite[u] = true;
        }

        for (int s : dag[u]) {
            if (reachable[u]) {
                reachable[s] = true;

                if (infinite[u]) {
                    infinite[s] = true;
                } else {
                    dp[s] = (dp[s] + dp[u]) % MOD;
                }
            }

            if (--indegree[s] == 0) {
                q.push(s);
            }
        }
    }

    if (infinite[dest]) {
        cout << "inf";
    } else {
        cout << dp[dest];
    }
}