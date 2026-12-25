#include <iostream>
#include <cstring>
using namespace std;
#define f(a, b, c) for(int a=b; a<c; ++a)
int R, C;
int arr[500][500];
int dp[500][500];
const int mv[4][2] = {
    {1, 0},
    {-1, 0},
    {0, 1},
    {0, -1}
};

void init() {
    cin >> R >> C;
    f(i, 0, R) {
        f(j, 0, C) {
            cin >> arr[i][j];
        }
    }
    memset(dp, -1, sizeof(dp));
}

int dfs(int r, int c) {
    int &ret = dp[r][c];
    if (ret != -1) return ret;
    if (r == R-1 && c == C-1) return 1;
    ret = 0;
    for (auto &[dr, dc] : mv) {
        int nr = r + dr, nc = c + dc;
        if (nr < 0 || nc < 0 || nr >= R || nc >= C) continue;
        if (arr[r][c] > arr[nr][nc]) {
            ret += dfs(nr,nc);
        }
    }
    return ret;
}

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    freopen("input.txt","r",stdin);
    init();

    cout << dfs(0, 0);
    return 0;
}