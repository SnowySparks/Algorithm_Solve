#include <iostream>
using namespace std;
const int N = 50'001;
int arr[N];
int dp[4][N];

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    freopen("input.txt","r",stdin);
    int n, l;
    cin >> n;
    for (int i = 1;i <= n; ++i) cin >> arr[i];
    cin >> l;  
    int ans = 0;

    for (int i = 1; i <= n; ++i) arr[i] += arr[i-1];
    
    for (int cnt = 1; cnt <= 3; ++cnt) {
        for (int i = cnt * l; i <= n; ++i) {
            dp[cnt][i] = max(dp[cnt][i-1], dp[cnt-1][i - l] + arr[i] - arr[i-l]);
            ans = max(ans, dp[cnt][i]);
        }
    }
    cout << ans;
    return 0;
}