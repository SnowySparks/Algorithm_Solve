#include <iostream>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;
typedef pair<int, int> pii;
int n;
vector<pair<int ,int> > arr;
vector<int> logger; // LIS 과정 통해 i가 가지는 LIS 인덱스값
vector<bool> needRemain;
vector<int> lst;

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    // freopen("input.txt","r",stdin);

    cin >> n;
    arr.resize(n); logger.resize(n); needRemain.resize(n);

    for (pii &a : arr) {
        cin >> a.first >> a.second;
    }
    
    // A 전깃줄 기준 정렬
    sort(arr.begin(), arr.end());

    int idx = 0;
    int lastLoc = 0;
    for (pii &a : arr) {
        int v = a.second;
        if (lst.empty() || lst.back() < v) {
            lst.push_back(v);
            logger[idx] = ( (int)lst.size() - 1 ); // 위치 기록
            lastLoc = idx; // LIS 최대값 갱신 할 때의 인덱스값
        }
        else {
            auto it = lower_bound(lst.begin(), lst.end(), v);
            int loc = it - lst.begin(); // 위치 기록
            logger[idx] = loc;
            *it = v;
        }
        ++idx;
    }
    //역추적
    for (int i = lastLoc, leftSize = lst.size() ; i >= 0; --i) {
        if (leftSize < 0) break;

        if (logger[i] == leftSize - 1) {
            //LIS값 1개씩 작아 질 떄 마다 남겨야 하는 것으로 기록
            needRemain[i] = true;
            leftSize--;
        }
    }

    cout << ( n - (int)lst.size() ) << '\n'; //없애야하는 개수 수
    for (int i = 0; i < n; ++i) {
        if (!needRemain[i]) cout << arr[i].first << '\n';
    }

    return 0;
}