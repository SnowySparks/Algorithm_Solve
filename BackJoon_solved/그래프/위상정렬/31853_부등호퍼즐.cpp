#include <iostream>
#include <cstring>
#include <queue>
#include <vector>
using namespace std;
#define f(a, b, c) for(int a=b; a<c; ++a)
const int N = 1'000'000;
int n;
vector<int> adj[N];
int indegree[N];
int arr[N];
int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    char ch;

    cin >> n; 
    f(r, 0, n) {
        f(c, 0, n-1) {
            cin >> ch;
            if (ch == '<') adj[r*n + c].push_back((r*n + c + 1));
            if (ch == '>') adj[(r*n + c+1)].push_back((r*n + c));
        }
    }
    f(r, 0, n-1) {
        f(c, 0, n) {
            cin >> ch;
            if (ch == '<') adj[r*n + c].push_back((r+1)*n + c);
            if (ch == '>') adj[(r+1)*(n) + c].push_back(r*n + c);
        }
    }
    queue<int> q;
    f(i, 0, n*n) {
        for (int &nxt : adj[i]) {
            indegree[nxt]++;
        }
    }
    f(i, 0, n*n) {
        if (indegree[i] == 0) q.push(i);
    }

    int cnt = 0;
    while (!q.empty())
    {
        int node = q.front(); q.pop();
        arr[node] = ++cnt;
        for (int &nxt : adj[node]) {
            --indegree[nxt];
            if (indegree[nxt] == 0) {
                q.push(nxt);
            }
        }
    }
    
    f(r, 0, n) {
        f(c, 0, n) {
            cout << arr[r*n + c] << ' ';
        }
        cout << '\n';
    }

    return 0;
}