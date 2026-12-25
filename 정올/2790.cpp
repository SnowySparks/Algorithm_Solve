#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Tire {
    int I;   // 안지름
    int O;   // 바깥지름
    int P;   // 가격
};

int main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);

    int N;
    cin >> N;

    vector<Tire> tire(N);

    for (int i = 0; i < N; ++i) {
        cin >> tire[i].I >> tire[i].O >> tire[i].P;
    }

    sort(tire.begin(), tire.end(),
        [](const Tire& a, const Tire& b) {
            return a.I < b.I;
        });
    vector<int> orderO(N);

    for (int i = 0; i < N; ++i)
        orderO[i] = i;

    sort(orderO.begin(), orderO.end(),
        [&](int a, int b) {
            return tire[a].O < tire[b].O;
        });

    vector<int> dp(N);

    int best = 0;
    int answer = 0;

    int j = 0;

    for (int i = 0; i < N; ++i) {
        while (j < N && tire[orderO[j]].O <= tire[i].I) {
            int idx = orderO[j];
            best = max(best, dp[idx]);
            ++j;
        }
        dp[i] = best + tire[i].P;
        answer = max(answer, dp[i]);
    }

    cout << answer << '\n';

    return 0;
}