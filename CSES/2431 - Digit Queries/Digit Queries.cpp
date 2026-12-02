#include <bits/stdc++.h>
// reusRIFX---
using namespace std;


#define int long long
#define endl "\n"

#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define vin(v) for(auto &x : v) cin >> x
#define vout(v) for(auto x : v) cout << x << " "

#define Y "YES"
#define N "NO"

const int INF = 1e18;
const int MAXN = 200005;
const int MOD = 1e+7;

void solve() {
    int k; cin >> k;

    int d = 1, count = 9, start = 1;
    while(k > d * count){
        k -= d * count;
        count *= 10;
        start *= 10;
        d++;
    }

    int num = start + (k - 1) / d;
    string s = to_string(num);

    cout << s[(k-1)%d]<< endl;
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t = 1;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}