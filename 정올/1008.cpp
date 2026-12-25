#include <iostream>
#include <cstring>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;
#define f(a, b, c) for (int a=b; a<c; ++a)
typedef pair<int ,int> pii;
#define START -1
#define END -2
#define BLOCK 0
struct Info {
    int r, c, cost;
};
const int N = 100;
const int INF = 1'000'000'000;
const int mv[4][2] = {
    {1, 0},
    {-1, 0},
    {0, 1},
    {0, -1},
};
int gh[N][N];
int dp[N][N];
int nt[N][N]; // need_time; 도착점 기준 최소 필요 시간
int n, T, sr, sc, er, ec;

bool is_in(int r, int c) {
    if (r < 0 || c < 0 || r >= n || c >= n) return false;
    return true;
}

void init() {
    cin >> n >> T;
    f(i, 0, n) {
        f(j, 0, n) {
            dp[i][j] = INF;
            cin >> gh[i][j];
            switch (gh[i][j])
            {
            case START:
                sr = i; sc = j;
                dp[i][j] = 0;
                break;
            case END:
                er = i; ec = j;
                break;
            }
        }
    }
}

void cal_need_time() {
    f(i, 0, n) f(j, 0, n) nt[i][j] = INF;
    nt[er][ec] = 0;
    queue<pii> q; q.push({er, ec});
    while (!q.empty())
    {
        int r = q.front().first;
        int c = q.front().second;
        q.pop();
        for (auto [dr, dc] : mv) {
            int nr = r + dr, nc = c + dc;
            if (!is_in(nr, nc)) continue;
            if (nt[nr][nc] < INF) continue;
            if (gh[nr][nc] == BLOCK) continue;
            nt[nr][nc] = nt[r][c] + 1;
            q.push({nr, nc});
        }
    }
}

int simulation() {
    int ans = INF;
    if (nt[sr][sc] > T) return -1;
    dp[sr][sc] = 0;
    queue<Info> q;
    q.push({sr, sc, 0});
    for (int nowt = 1; nowt <= T; ++nowt) {
        int qsize = (int) q.size(); 
        f(qz, 0, qsize) {
            int r = q.front().r;
            int c = q.front().c;
            int cost = q.front().cost;
            q.pop();

            for (auto [dr, dc] : mv) {
                int nr = r + dr, nc = c + dc;
                if (!is_in(nr, nc)) continue;
                if (gh[nr][nc] == BLOCK) continue;
                if (nowt + nt[nr][nc] > T) continue;
                if (dp[nr][nc] <= cost + max(gh[nr][nc], 0)) continue;
                dp[nr][nc] = cost + max(gh[nr][nc], 0);
                if (nr == er && nc == ec) {
                    ans = min(ans, dp[nr][nc]);
                    continue;
                }
                q.push({nr, nc, dp[nr][nc]});
            }
        }
    }
    return (ans >= INF ? -1 : ans);
}

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);
    init();
    cal_need_time();
    cout << simulation();
    return 0;
}