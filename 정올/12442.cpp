#include <iostream>
#include <string>
#include <vector>
#include <cstring>
using namespace std;
const int MAXN = 300'001;

int dp[MAXN];
char inp[MAXN+1];

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);
    int n; cin >> n;
    cin >> (inp+1);
    memset(dp, -1, sizeof(dp));
    dp[0] = 0;
    for (int idx = 2; idx <= n; ++idx) {
        if (idx >= 2 && dp[idx-2] != -1) {
            int c = 0, f = 0;
            for (int p = idx - 1; p <= idx; ++p) {
                if (inp[p] == 'C') c++;
                if (inp[p] == 'F') f++;
            }
            if (c == 2) dp[idx] = max(dp[idx], dp[idx-2] + 4);
            if (c == 1 && f == 1) dp[idx] = max(dp[idx], dp[idx-2] + 3);
        }
        if (idx >= 3 ) {
            if (dp[idx-3] == -1) continue;
            int c = 0, f = 0;
            for (int p = idx - 2; p <= idx; ++p) {
                if (inp[p] == 'C') c++;
                if (inp[p] == 'F') f++;
            }
            if (c == 3) dp[idx] = max(dp[idx], dp[idx-3] + 7);
            if (c == 2 && f == 1) dp[idx] = max(dp[idx], dp[idx-3] + 5);
            
        }
    }
    cout << dp[n];

    return 0;
}