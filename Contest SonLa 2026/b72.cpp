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
int n;
ll a[MAXN];

int main(){
    FAST_IO

    cin >> n;

    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }

    ll res = 0;
    ll fval = a[1];
    
    for(int i = 1; i < n; i++){
        ll diff = a[i + 1] - a[i];
        res += abs(diff);
        if(diff < 0) fval += diff;
    }

    res += abs(fval);

    cout << res << '\n';

    return 0;
}