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
    int n, k, p; cin >> n >> k >> p;
    vector<int> a(n);
    vin(a);

    sort(all(a));
    int ki = 0, kth_sum = 0, total_sum = 0;
    for(int i = 0; i < n; i++){
        if(ki >= k){
            total_sum+= max(kth_sum, p);
            kth_sum = 0;
            ki = 0;
        }

        kth_sum+= a[i];
        ki++;
    }
    if(ki >= k) total_sum+= max(kth_sum, p);
    else total_sum += kth_sum;
    
    cout << total_sum << endl;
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