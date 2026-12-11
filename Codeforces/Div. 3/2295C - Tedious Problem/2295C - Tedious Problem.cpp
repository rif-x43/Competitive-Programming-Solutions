#include <bits/stdc++.h>
// reusRIFX---
using namespace std;


#define int long long
#define endl "\n"

#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define vin(v) for(auto &x : v) cin >> x
#define vout(v) for(auto x : v) cout << x << ""

#define Y "YES"
#define N "NO"

const int INF = 1e18;
const int MAXN = 200005;
const int MOD = 1e+7;

void solve() {
    int n, x; cin >> n >> x;
    vector<int> v(n);
    vin(v);

    bool isPossible = true;
    vector<char> sym;
    sym.push_back('-');
    for(int i = 1; i < n; i++){
        if(v[i] < v[i - 1]){
            if (((v[i] + x) >= v[i - 1]) && ((v[i] * x) >= v[i - 1])){
                if((v[i] + x) < (v[i] * x)){
                    v[i]+=x;
                    sym.push_back('+');
                } else {
                    v[i]*=x;
                    sym.push_back('*');
                }
            } else if((v[i] * x) >= v[i - 1]){
                v[i]*=x;
                sym.push_back('*');
            } else {
                v[i]+=x;
                sym.push_back('+');
            }
        } else sym.push_back('-');

        if(v[i] < v[i - 1]){
            cout << -1 << endl;
            return;
        }
    }
    vout(sym);
    cout << endl;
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