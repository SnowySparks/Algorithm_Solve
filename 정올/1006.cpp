#include <iostream>
#include <cstring>
#include <algorithm>
#include <queue>
using namespace std;
int N, M;
// 동 남 서 북
int v[100][100][4];
int mp[100][100];
const int mv[4][2] = {
    {0, 1}, // 동
    {1, 0}, //남
    {0, -1}, //서
    {-1, 0} //북
};

int chg_dir(int in_dir) {
    // 동 1, 서 2, 남 3, 북 4 -> 동 0, 남 1, 서 2, 북 3
    switch (in_dir)
    {
    case 1:
        return 0;
        break;
    case 2:
        return 2;
        break;
    case 3:
        return 1;
        break;
    case 4:
        return 3;
        break;
    }
    return -1; //dummy
}

struct Info {
    int r, c, d;
};

Info s, e; //start. end

void init() {
    cin >> N >> M;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            cin >> mp[i][j];
        }
    }
    cin >> s.r >> s.c >> s.d;
    s.r--; s.c--;
    s.d = chg_dir(s.d);
    cin >> e.r >> e.c >> e.d;
    e.r--; e.c--;
    e.d = chg_dir(e.d);
    memset(v, -1, sizeof(v));
    v[s.r][s.c][s.d] = 0;
}

void simulation() {
    queue<Info> q; 
    q.push(s);
    while (!q.empty())
    {
        Info front = q.front(); q.pop();
        int r = front.r, c = front.c, d = front.d;
        
        for (int nd = 0; nd <= 3; ++nd) {
            int rotate_cost = min( abs(nd - d), 4 - abs(nd - d));

            // 이동
            for (int dist = 0; dist <= 3; ++dist) {
                int nr = r + mv[nd][0] * dist, nc = c + mv[nd][1] * dist;
                if (nr < 0 || nc < 0 || nr >= N || nc >= M) continue;
                if (mp[nr][nc] == 1) break;
                if (v[nr][nc][nd] != -1) continue;
                v[nr][nc][nd] = v[r][c][d] + rotate_cost + (dist == 0 ? 0 : 1);
                q.push({nr, nc, nd});
            }
        }
    }
    cout << v[e.r][e.c][e.d];
}

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);
    init();
    simulation();

    return 0;
}