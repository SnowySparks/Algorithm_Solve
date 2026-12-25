#include <iostream>
#include <cstring>
#include <vector>
using namespace std;
int n;
int r[3] = {0, };

vector<int> init() {
    cin >> n;
    vector<int> arr(n);
    for (int &a : arr) cin >> a;
    for (int &a : arr) r[a%3]++;
    return arr;
}
int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    vector<int> arr = init();

    if ((r[0] - 1) > (r[1] + r[2])) {
        cout << -1;
        return 0;
    }
    if ((r[0] == 0) && (r[1] > 0 && r[2] > 0)) {
        cout << -1;
        return 0;
    }
    vector<int> r;

    

    return 0;
}