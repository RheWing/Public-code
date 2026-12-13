#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task ""

const int MAXN = 5e5 + 5;
ll n, v;
ll a[MAXN], r[MAXN];

int main(){
    FAST_IO

    cin >> n >> v;
    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }

    for(int i = 1; i <= n; i++) r[i] = a[i] % v;
    
    sort(r + 1, r + n + 1);

    ll res = r[1] + v - r[n];

    for(int i = 1; i < n; i++){
        res = max(res, r[i + 1] - r[i]);
    }

    ll ans = v - res;
    cout << (ans + 1) / 2 << '\n';
    return 0;
}