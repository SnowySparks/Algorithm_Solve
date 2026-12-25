#include <string>
#include <iostream>
#include <cstring>
using namespace std;

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int Q; cin >> Q;
    int cnt[10];
    string n; int k;
    int ans = 0;
    while(Q--) {
        memset(cnt, 0, sizeof(cnt));
        cin >> n >> k;
        for (char ch : n) {
            int num = (int)(ch - '0');
            cnt[num]++;
        }
        
        if (cnt[k] > 0) {
            cout << 0 << '\n';
            continue;
        }

        else {
            ans = 100;
            int a = n.back() - '0' - k;
            if (a <= 0) {
                ans = min(ans, -a);
            }
            else {
                ans = min(ans, 10-a);
            }

            // +1 해서 앞자리 숫자가 달라지는 경우
            int i = n.size() - 2;
            memset(cnt, 0, sizeof(cnt));
            cnt[0]++;
            bool isnine = true;
            while (i >= 0 ) {
                if (n[i] == '9') {
                    cnt[0]++;
                }
                else {
                    if (isnine) {
                        isnine=false;
                        cnt[ (n[i] - '0') + 1 ]++;
                        break;
                    }
                }
                --i;
            }
            if (isnine) {
                cnt[1]++;
            }

            if (cnt[k] > 0) {
                ans = min(ans, 10 - (n.back() - '0'));
            }
            cout << ans << '\n';
        }
    }


    return 0;
}