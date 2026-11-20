#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const ll MOD = 1000000009LL;

ll calc(ll n){
    ll res = 0;
    while(n > 0){
        ll k = (n + 1) / 2;
        k %= MOD;
        res = (res + (k * k) % MOD) % MOD;
        n /= 2;
    }
    return res;
}

void solve(){
    ll l, r;
    cin >> l >> r;
    ll res = (calc(r) - calc(l - 1) + MOD) % MOD;
    cout << res << '\n';
}

int main(){
    FAST_IO
    
    int t; cin >> t;

    while(t--){
        solve();
    }
    return 0;
}
