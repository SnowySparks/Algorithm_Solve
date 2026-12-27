#include <iostream>
#include <cstring>
#include <algorithm>
#include <vector>
#include <queue>
using namespace std;
typedef pair<int ,int> pii;

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);
    int n, m; cin >> n >> m;
    vector<pii> w(n);
    for (pii &p : w) {
        cin >> p.first >> p.second;
        p.second += p.first;
    }
    sort(w.begin(), w.end());

    priority_queue<int, vector<int>, greater<int> > pq; // [시작시간-m, 시작시간] 끝난 Workstation
    
    int cnt = 0;
    for (pii &p : w) {
        while (!pq.empty() && pq.top() < p.first - m) pq.pop();
        if (pq.empty() || pq.top() > p.first) {
            ++cnt;
            pq.push(p.second);
        }
        else {
            pq.pop();
            pq.push(p.second);
        }
    }
    cout << n-cnt;
    return 0;
}