#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int n;
    cin >> n;

    vector<int> a(n), b(n), c(n), d(n);

    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> b[i] >> c[i] >> d[i];
    }

    int len = n * n;

    vector<int> m1(len), m2(len);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int idx = i * n + j;

            m1[idx] = a[i] + b[j];
            m2[idx] = c[i] + d[j];
        }
    }

    sort(m1.begin(), m1.end());
    sort(m2.begin(), m2.end());

    int l = 0;
    int r = len - 1;

    long long ans = 0;

    while (l < len && r >= 0) {
        long long sum = (long long)m1[l] + m2[r];

        if (sum < 0) ++l;
        else if (sum > 0) --r;
        else {
            long long cnt1 = 0;
            long long cnt2 = 0;

            int v1 = m1[l];
            int v2 = m2[r];

            while (l < len && m1[l] == v1) {
                ++cnt1;
                ++l;
            }

            while (r >= 0 && m2[r] == v2) {
                ++cnt2;
                --r;
            }

            ans += cnt1 * cnt2;
        }
    }

    cout << ans << '\n';

    return 0;
}