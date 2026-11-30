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
    int n; cin >> n;
    vector<int> v(n);
    vin(v);

    int sum = accumulate(all(v), 0);
    if(sum == n and n > 1) cout << -1 << endl;
    else if (sum == n - 2 + v[0] + v[n-1]) cout << sum - n + 1 << endl;
    else cout << sum - 1 << endl;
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