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

void toh(int disk, int source, int auxiliary, int destination){
    if(disk == 0) return;
    toh(disk - 1, source, destination, auxiliary);
    cout << source << " " << destination << endl;
    toh(disk - 1, auxiliary, source, destination);
}

void solve() {
    int n; cin >> n;
    cout << (1 << n) - 1 << endl;
    toh(n, 1, 2, 3);
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t = 1;
    //cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}