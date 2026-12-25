#include <iostream>
#include <cstring>
using namespace std;
int dp[21][301]; // 기업, 총 투자액
int inp[21][301];
pair<int ,int> prv[21][301]; // 현재 <기업, 투자액> 에 도달하는데 이전 위치
int total[21];

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);
    int N, M;
    cin >> N >> M;

    for (int money = 1; money <= N; ++money) {
        int i; cin >> i;
        for (int corp = 1; corp <= M; ++corp) {
            cin >> inp[corp][i];
        }
    }

   for (int money = 1; money <= N; ++money) {
        for (int corp = 1; corp <= M; ++corp) {
            int &r = dp[corp][money];
            for (int j = 0; j <= money; ++j) { //추가 추가 투자액
                int res = dp[corp-1][money - j] + inp[corp][j];
                if (r < res) {
                    r = res;
                    prv[corp][money] = {corp-1, money - j};
                }
            }
        }
    }
    cout << dp[M][N] << '\n';
    
    int corp = M, money = N; //coin, corp
    while (corp > 0 && money > 0) {
        int prevCorp = prv[corp][money].first;
        int prevMoney = prv[corp][money].second;
        total[corp] += (money - prevMoney);
        corp = prevCorp;
        money = prevMoney;
    }

    for (int i = 1; i <= M; ++i) cout << total[i] << ' ';

    return 0;
}