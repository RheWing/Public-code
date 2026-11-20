#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const int MOD = 17082003;
int m, n;
string g[400];
int dp[2][401][401];

int main(){
    FAST_IO

    cin >> m >> n;
    for(int i = 0; i < m; i++) cin >> g[i];

    int T = m + n - 2;
    int cur = 0;

    if(g[0][0] == g[m - 1][n - 1]) dp[cur][0][m - 1] = 1;

    int K = T / 2;
    for(int k = 0; k < K; k++){
        int nxt = cur ^ 1;
        int nk = k + 1;
        for(int a = 0; a < m; a++) for(int b = 0; b < m; b++) dp[nxt][a][b] = 0;

        for(int a = 0; a < m; a++){
            int c1 = nk - a;
            if(c1 < 0 || c1 >= n) continue;
            for(int b = 0; b < m; b++){
                int c2 = T - nk - b;
                if(c2 < 0 || c2 >= n) continue;
                if(g[a][c1] != g[b][c2]) continue;
                ll v = dp[cur][a][b];
                if(a > 0) v += dp[cur][a - 1][b];
                if(b + 1 < m) v += dp[cur][a][b + 1];
                if(a > 0 && b + 1 < m) v += dp[cur][a - 1][b + 1];
                dp[nxt][a][b] = v % MOD;
            }
        }
        cur = nxt;
    }

    ll res = 0;
    for(int r = 0; r < m; r++){
        res += dp[cur][r][r];
        if(T % 2 == 1 && r + 1 < m) res += dp[cur][r][r + 1];
    }
    
    cout << res % MOD << "\n";
    return 0;
}