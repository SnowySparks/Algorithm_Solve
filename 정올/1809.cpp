#include <iostream>
#include <stack>
#include <vector>
using namespace std;
#define INF = 1,000,000,000
char inp[500'001];

int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("input.txt","r",stdin);

    int n, k; cin >> n >> k;
    cin >> inp;
    stack<char> s;

    for (int i = 0; i < n; ++i) {
        while(!s.empty() && s.top() < inp[i] && k-- > 0) {
            s.pop();
        }
        s.push(inp[i]);
    }

    vector<char> ans((int)s.size());
    int i = 0, ans_size = s.size();
    while (!s.empty()) {
        ans[ans_size - 1 - i] = s.top();
        s.pop();
        i++;
    }
    for (char c : ans) cout << c;

    return 0;
}
