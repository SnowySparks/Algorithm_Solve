#include <iostream>
#include <cstring>
#include <algorithm>
#include <queue>
using namespace std;
struct Process {
    int id, t, priority;
    bool operator<(const Process &other) const {
        if (priority == other.priority) {
            return id > other.id;
        }
        return priority < other.priority;
    }
};
int T, n;
priority_queue<Process> pq;

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);
    cin >> T >> n;
    for (int i = 0; i < n; ++i) {
        Process p;
        cin >> p.id >> p.t >> p.priority;
        pq.push(p);
    }

    for (int nowTime = 1; nowTime <= T; ++nowTime) {
        if (!pq.empty()) {
            Process p = pq.top(); pq.pop();
            p.t--; p.priority--;
            cout << p.id << '\n';

            if (p.t > 0) pq.push(p);
        }
        else {
            break;
        }
    }
    return 0;
}