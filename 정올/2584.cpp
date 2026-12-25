#include <iostream>
#include <cstring>
#include <algorithm>
#include <vector>
#include <unordered_map>
using namespace std;
typedef pair<int ,int> pii;
const int maxN = 300'000;
int N, S;
struct draw
{
    int h, c; // idx, height, cost
};

unordered_map<int ,int> hidx; // height : idx
vector<draw> drawings; //height, price
vector<int> heights;
vector<long long> dp;

int upper_bound(int target_h) {
    int l = 0, r = N;
    while (l < r)
    {
        int mid = ( (l + r) >> 1);
        if (drawings[mid].h <= target_h) {
            l = mid + 1;
        }
        else {
            r = mid;
        }
    }
    return r;
}

void init() {
    cin >> N >> S;
    drawings.resize(N);
    dp.resize(N+1);
    for (draw &d : drawings) cin >> d.h >> d.c;
    sort(drawings.begin(), drawings.end(), [](draw &a, draw &b){
        if (a.h == b.h) {
            return a.c < b.c;
        }
        return a.h < b.h;
    });
}

long long cal() {
    long long ans = 0;
    int i = 0;
    for (draw &d : drawings) {
        int didx = upper_bound(d.h - S);
        int left_height = (didx <= 0 ? 0 : d.h - drawings[didx-1].h);
        if (left_height < S) {
            dp[i] = dp[max(0, i-1)];
        }
        if (didx == 0) dp[i] = max(dp[max(0, i-1)], 1LL*d.c);
        else {
            dp[i] = max(dp[i-1], dp[didx-1] + d.c);
        }
        ans = max(ans, dp[i]);
        ++i;
    }
    return ans;
}


int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);
    init();
    cout << cal();
    return 0;
}