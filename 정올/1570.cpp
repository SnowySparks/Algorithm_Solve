#include <iostream>
#include <cstring>
#include <algorithm>
#include <queue>
#include <vector>
using namespace std;
priority_queue<int> l;
priority_queue<int, vector<int>, greater<int> > r;

void push(int number) {

    if (l.empty() || number <= l.top()) {
        l.push(number);
    }
    else {
        r.push(number);
    }
    
    // 크기 조정
    if (l.size() < r.size()) {
        l.push(r.top());
        r.pop();
    }
    else if (l.size() > r.size() + 1) {
        r.push(l.top());
        l.pop();
    }
}

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    freopen("input.txt","r",stdin);
    int n; cin >> n;
    int num; cin >> num; l.push(num); 
    cout << l.top() << '\n';
    n--;
    int a, b;
    while (n>0)
    {
        int a, b;
        cin >> a >> b;
        push(a); push(b);
        cout << l.top() << '\n';
        n-=2;
    }
    

    return 0;
}