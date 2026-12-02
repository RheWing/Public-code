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
int n;
int a[MAXN], L[MAXN], R[MAXN], dpL[MAXN], dpR[MAXN], maxL[MAXN];

int main(){
    FAST_IO

    cin >> n;

    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }

    for(int i = 1; i <= n; i++){
        L[i] = dpL[a[i] - 1] + 1;
        dpL[a[i]] = max(dpL[a[i]], L[i]);
    }

    for(int i = n; i >= 1; i--){
        R[i] = dpR[a[i] + 1] + 1;
        dpR[a[i]] = max(dpR[a[i]], R[i]);
    }

    int blen = 0;
    for(int i = 1; i <= n; i++){
        if(L[i] + 1 > blen) blen = L[i] + 1;
    }

    for(int j = 1; j <= n; j++){
        int v = a[j];
        if(v >= 2 && maxL[v - 2] > 0){
            int cur = maxL[v - 2] + 1 + R[j];
            if(cur > blen) blen = cur;
        }
        maxL[v] = max(maxL[v], L[j]);
    }

    cout << blen << '\n';

    return 0;
}