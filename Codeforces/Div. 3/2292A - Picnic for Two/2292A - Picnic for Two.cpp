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
    int l, a, b; cin >> l >> a >> b;
    vector<int> cakes(l,0);

    int i = 0;
    while(cakes[i]<1){
        cakes[i]++;
        i = (i + a) % l;
    }

    i = 0;
    while(cakes[i]<2){
        cakes[i]+=2;
        i = (i + b) % l;
    }

    int res = 0;
    for(auto x : cakes) if(x >= 3) res++;

    cout << res << endl;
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