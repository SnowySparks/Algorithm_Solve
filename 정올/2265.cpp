#include <iostream>
#include <cstring>
#include <queue>
#include <vector>
#include <unordered_map>
using namespace std;
const int MAXN = 100'000;
const int MAXK = 30;
int n, k;
char ch[31];
int w[MAXN+1]; //  w[인덱스]=값
unordered_map<int ,int> ht; // <값, 인덱스>
vector<int> adj[MAXN+1];
int v[MAXN+1]; // 방문거리
int p[MAXN+1]; // 경로

void init() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) {
        int num = 0;
        memset(ch, 0, sizeof(ch));
        cin >> ch;
        for (int j = 0; j < k; ++j) {
            num += ( (1 << (k - 1 - j)) * (ch[j]=='0' ? 0 : 1 ) );
        }
        w[i] = num;
        ht[num] = i;
    }
}

void prep() {
    //bit 단 하나만 차이나는 것끼리 연결
    for (int i = 1; i <= n; ++i) {
        int num = w[i];
        for (int idx = 0; idx < k; ++idx) {
            int diff_num = num ^ (1 << idx);
            if (ht.find(diff_num) != ht.end()) {
                adj[i].push_back(ht[diff_num]);
            }
        }
    }
}


void simulation(int start_loc) {
    memset(v, -1, sizeof(v));
    memset(p, -1, sizeof(p));
    p[start_loc] = 1;
    queue<int> q;
    q.push(start_loc); v[start_loc] = 0;

    while (!q.empty())
    {
        int loc = q.front(); q.pop();
        for (int nxt : adj[loc]) {
            if (v[nxt] != -1) continue;
            v[nxt] = v[loc] + 1;
            q.push(nxt); 
            p[nxt] = loc;
        }
    }
}

void query() {
    int q; cin >> q;
    while (q--)
    {   
        int end_idx; cin >> end_idx;

        if (v[end_idx] == -1) {
            cout << -1 << '\n';
            continue;
        }
        vector<int> lst;
        for (int i = end_idx; i != 1; i = p[i]) {
            lst.push_back(p[i]);
        }
        for (int i = (int)lst.size() - 1; i >= 0; --i) {
            cout << lst[i] << ' ';
        }
        cout << end_idx;
        cout << '\n';
    }
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    freopen("input.txt","r",stdin);
    init();
    prep();
    simulation(1);
    query();
    return 0;
}