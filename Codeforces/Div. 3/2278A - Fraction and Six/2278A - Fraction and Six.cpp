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
    int s1, s2; cin >> s1 >> s2;
    string nom, denom; cin >> nom >> denom;

    vector<int> freq(26);
    for(char x : nom){
        int i = x - 'a';
        freq[i]++;
    }

    for(char x : denom){
        int i = x - 'a';
        freq[i]--;
    }

    for(int i = 0; i < 26; i++){
        if(i == 18 || i == 8 || i == 23){
            if(freq[i] != 1){
                cout << N << endl;
                return;
            }
        }
        else if(freq[i] != 0){
            cout << N << endl;
            return;
        }
    }

    cout << Y << endl;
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