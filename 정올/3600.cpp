#include <iostream>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
int n;
const int N = 300'001;
vector<int> adj[N];
int start_order_num[N];
int end_order_num[N];
int tmp = 0;

int segtree[4*N];


void init_tree() {
    cin >> n;
    int a, b;
    for (int i = 0; i < n-1; ++i) {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
}

void dfs(int node, int pnode) {
    start_order_num[node] = ++tmp;
    for (int nxt : adj[node]) {
        if (nxt == pnode) continue;
        dfs(nxt, node);
    }
    end_order_num[node] = tmp; 
}

void update(int node, int arr_l, int arr_r, int idx, int change_value) {
    if (idx < arr_l || idx > arr_r) return;
    if (arr_l == arr_r) {
        segtree[node] = change_value;
        return;
    }
    int mid = ((arr_l + arr_r) >> 1);
    if (idx <= mid) {
        update(node * 2, arr_l, mid, idx, change_value);
    } else {
        update(node * 2 + 1, mid + 1, arr_r, idx, change_value);
    }

    segtree[node] = segtree[2*node] + segtree[2*node + 1];
}

int range_cal(int node, int arr_l, int arr_r, int arr_fr, int arr_to) {
    if (arr_fr <= arr_l && arr_r <= arr_to) return segtree[node];
    if (arr_r < arr_fr || arr_to < arr_l) return 0;
    int mid = ((arr_l + arr_r) >> 1);
    return range_cal(2*node, arr_l, mid, arr_fr, arr_to) + range_cal(2*node + 1, mid+1, arr_r, arr_fr, arr_to);
}

void query() {
    int q; cin >> q;
    int cmd;
    int a, x;
    while (q--)
    {
        cin >> cmd;
        switch (cmd)
        {
        case 1:
            cin >> a >> x;
            update(1, 1, n, start_order_num[a], x);
            break;
        case 2:
            cin >> a;
            cout << range_cal(1, 1, n, start_order_num[a], end_order_num[a]) << '\n';
            break;
        default:
            break;
        }
    }
}

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);
    init_tree();
    dfs(1, -1);
    query();
    return 0;
}