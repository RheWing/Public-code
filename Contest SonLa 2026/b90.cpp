#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task ""

const int MAXN = 2e5 + 5;
const ll MOD = 1e9 + 9;
int n;
ll f[MAXN];

ll p(ll base, ll exp){
    ll res = 1;
    base %= MOD;
    while(exp){
        if(exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }

    return res;
}

ll ngdMOD(ll n){
    return p(n, MOD - 2);
}

int main(){
    FAST_IO

    cin >> n;

    if(n % 2 == 1){
        cout << 0 << '\n';
        return 0;
    }

    int k = n / 2;
    f[0] = 1;
    for(int i = 1; i <= n; i++) f[i] = (f[i - 1] * i) % MOD;

    ll num = f[2 * k - 1];
    ll den = (f[k] * f[k - 1]) % MOD;
    ll c = (num * ngdMOD(den)) % MOD;

    ll res = (2 * c) % MOD;
    cout << res << '\n';

    return 0;
}