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

vector<int> getDivs(int n) {
    vector<int> d, big;
    for (int i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            d.push_back(i);
            if (i != n / i) big.push_back(n / i);
        }
    }
    d.insert(d.end(), big.rbegin(), big.rend());
    return d;
}

void solve() {
    int a, b; cin >> a >> b;

    if(a == b){
        cout << -1 << endl;
        return;
    }

    set <int> s;
    for(auto x : getDivs(a)) s.insert(x);
    for(auto x : getDivs(b)) s.insert(x);

    for(auto x : s){
        if(a % x != b % x){
            cout << x << endl;
            return;
        }
    }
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