#include <iostream>
#include <vector>
#include <algorithm>
#include <cstring>
#include <queue>
using namespace std;
int n, m;
struct Edge {
    int u1, u2, c;
};
vector<Edge> edges;
vector<int> parent;
int findp(int node) {
    if (node == parent[node]) return node;
    return parent[node] = findp(parent[node]);
}

bool is_same_parent(int a, int b) {
    return findp(a) == findp(b);
}

void unite(int a, int b) {
    a = findp(a);
    b = findp(b);

    parent[max(a, b)] = min(a, b);
}

void init() {
    cin >> n >> m;
    edges.resize(m);
    parent.resize(n+1);

    for (int i = 1; i <= n; ++i) parent[i] = i;
    for (Edge &e : edges) {
        cin >> e.u1 >> e.u2 >> e.c;
    }

    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b){
        return a.c > b.c;
    });
}

int simulation() {
    int ans = 0, edge_cnt = 0;
    for (Edge &e : edges) {
        if (!is_same_parent(e.u1, e.u2)) {
            ans += e.c;
            edge_cnt++;
            unite(e.u1, e.u2);

            if (edge_cnt >= n-1) break;
        }
    }
    return ans;
}


int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    init();
    cout << simulation();

    return 0;
}