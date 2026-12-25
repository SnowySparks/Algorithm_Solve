#include <iostream>
#include <vector>
#include <cstring>
#include <algorithm>
#define f(a, b, c) for(int a = b; a < c; ++a)
typedef long long ll;
using namespace std;
const ll MAXV = 1'000'000'000'000'000'000;
int N = 0;
vector<ll> arr;
vector<ll> pre;
ll accrued = 0;

void init() {
    cin >> N;
    arr.resize(N+1);
    pre.resize(N+1);
    f(i, 1, N+1) cin >> arr[i];
    sort(arr.begin(), arr.end());
    f(i, 1, N+1) pre[i] = pre[i-1] + arr[i];
}

void add() {
    ll a;
    cin >> a;
    if (accrued > 0) {
        f(i, 1, N+1)
            arr[i] += accrued;
    }
    accrued = 0;
    auto it = lower_bound(arr.begin() + 1, arr.end(), a);
    arr.insert(it, a);
    N++;
    pre.resize(N + 1);
    pre[0] = 0;
    f(i, 1, N+1)
        pre[i] = pre[i-1] + arr[i];
}

void enforce() {
    ll v = 0; cin >> v;
    accrued += v;
}

ll cal() {
    ll p; cin >> p;
    if (p <= 0) {
        return arr[1] + accrued;
    }
    if (p >= arr[N] * N - pre[N]) {
        return accrued + (p + pre[N]) / N;
    }
    ll l = 1, r = N;
    int idx = 1;
    while (l <= r) {
        int mid = ( l + r ) / 2;
        // arr[mid]까지 올리는 데 필요한 비용
        ll cost = mid * arr[mid] - pre[mid];
        if (cost <= p) {
            idx = mid;
            l = mid + 1;
        }
        else {
            r = mid - 1;
        }
    }
    ll cost = idx * arr[idx] - pre[idx];
    return arr[idx] + accrued + (p - cost) / idx;
}


int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt", "r", stdin);
    int Q; cin >> Q;
    while(Q--) {
        int cmd; cin >> cmd;
        switch(cmd) {
            case 100:
                init();
                break;
            case 200:
                add();
                break;
            case 300:
                enforce();
                break;
            case 400:
                cout << cal() << '\n';
                break;
        }
    }
    return 0;
}