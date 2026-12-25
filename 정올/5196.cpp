#include <iostream>
#include <cstring>
#include <vector>
#include <unordered_map>
using namespace std;
int n;

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt", "r", stdin);
    cin >> n;

    vector<int> arr(n);
    for (int &x : arr) cin >> x;

    int maxKeep = 2;

    for (int i = 0; i < n; i++) {
        unordered_map<int, int> cnt;

        for (int j = i + 1; j < n; j++) {
            int diff = arr[j] - arr[i];
            int dist = j - i;

            // 공차-정수만
            if (diff % dist != 0)
                continue;

            int d = diff / dist;

            // 
            maxKeep = max(maxKeep, ++cnt[d] + 1);
        }
    }

    cout << n - maxKeep << '\n';

    return 0;
}
