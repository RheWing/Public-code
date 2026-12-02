#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const ll INF = 4e18;
const int MAXN = 1e6 + 5;
const int SZ = 1 << 20;
int n;
ll x[MAXN];
ll stmn[2 * SZ], stmx[2 * SZ];

int querymn(int pos, ll val){
    int p = pos + SZ;
    if(stmn[p] <= val) return pos;
    while(true){
        while(p & 1) p >>= 1;   
        if(p == 0) return -1;
        p++;                    
        if(stmn[p] <= val) break;
    }
    while(p < SZ){
        p <<= 1;
        if(stmn[p] > val) p++;
    }
    return p - SZ;
}

int querymx(int pos, ll val){
    int p = pos + SZ;
    if(stmx[p] > val) return pos;
    while(true){
        while(!(p & 1)) p >>= 1; 
        if(p == 1) return -1;
        p--;                    
        if(stmx[p] > val) break;
    }
    while(p < SZ){
        p = 2 * p + 1;
        if(stmx[p] <= val) p--;
    }
    return p - SZ;
}

int main(){
    FAST_IO

    cin >> n;
    for(int i = 0; i < n; i++) cin >> x[i];

    fill(stmn, stmn + 2 * SZ, INF);
    fill(stmx, stmx + 2 * SZ, -INF);

    for(int i = 0; i < n; i++){
        stmn[SZ + i] = (i < n - 1) ? 2 * x[i] - x[i + 1] : -INF;
        stmx[SZ + i] = (i > 0) ? 2 * x[i] - x[i - 1] : INF;
    }
    for(int i = SZ - 1; i >= 1; i--){
        stmn[i] = min(stmn[2 * i], stmn[2 * i + 1]);
        stmx[i] = max(stmx[2 * i], stmx[2 * i + 1]);
    }

    for(int i = 0; i < n; i++){
        int l = i, r = i, res;
        while(true){
            if(l == 0){
                res = n - 1;
                break;
            }
            int rp = querymn(r, x[l - 1]);
            if(rp == n - 1){
                res = 0;
                break;
            }
            r = rp;
            int lp = querymx(l - 1, x[r + 1]);
            if(lp == 0){
                res = n - 1;
                break;
            }
            l = lp;
            r = r + 1;
        }
        cout << res << ' ';
    }
    cout << '\n';

    return 0;
}