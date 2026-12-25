#include <iostream>
#include <algorithm>
#include <deque>
#include <vector>
using namespace std;


int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0);
    // freopen("input.txt","r",stdin);
    // <idx, value>
    deque<pair<int ,int> > l, h; // lower, highter //-> 오름차순, 내림차순
    vector<int> la, ha; // lower, highter //-> 오름차순, 내림차순 정답

    int n, len; cin >> n >> len;

    for (int i = 0; i < n; ++i) {
        int a; cin >> a;

        while (!l.empty() && l.back().second >= a) l.pop_back();
        while (!h.empty() && h.back().second <= a) h.pop_back();

        l.push_back({i, a});
        h.push_back({i, a});

        while (!l.empty() && l.front().first < (i - len + 1)) l.pop_front();
        while (!h.empty() && h.front().first < (i - len + 1)) h.pop_front();

        if ( i >= len - 1 ) {
            la.push_back(l.front().second);
            ha.push_back(h.front().second);
        }
    }

    for (int &a : la) cout << a << ' ';
    cout << '\n';
    for (int &a : ha) cout << a << ' ';

    return 0;
}