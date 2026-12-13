#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task ""

const int N = 5e4 + 5;
const int INF = 1e9;

int n, k;
string s;
int p[N];
int dp[10][10], ndp[10][10];

int solve(int T, int delta){
    if(T > 0) return 0;

    for(int u = 0; u <= k; u++)
        for(int o = 0; o <= k; o++) dp[u][o] = -INF;
    dp[0][0] = (T == 0);

    for(int i = 1; i < n; i++){
        for(int u = 0; u <= k; u++)
            for(int o = 0; o <= k; o++) ndp[u][o] = -INF;

        char c = s[i - 1];
        bool can_open  = (delta == -2 && c == '(') || (delta == 2 && c == ')');
        bool can_close = (delta == -2 && c == ')') || (delta == 2 && c == '(');

        for(int u = 0; u <= k; u++){
            for(int o = 0; o <= u; o++){
                int cur = dp[u][o];
                if(cur == -INF) continue;

                int val = p[i] + o * delta;
                if(val >= T)
                    ndp[u][o] = max(ndp[u][o], cur + (val == T));

                if(can_open && u < k){
                    val = p[i] + (o + 1) * delta;
                    if(val >= T)
                        ndp[u + 1][o + 1] = max(ndp[u + 1][o + 1], cur + (val == T));
                }

                if(can_close && o > 0){
                    val = p[i] + (o - 1) * delta;
                    if(val >= T)
                        ndp[u][o - 1] = max(ndp[u][o - 1], cur + (val == T));
                }
            }
        }
        memcpy(dp, ndp, sizeof(dp));
    }

    int res = 0;
    char c = s[n - 1];
    bool can_close = (delta == -2 && c == ')') || (delta == 2 && c == '(');

    for(int u = 0; u <= k; u++){
        res = max(res, dp[u][0]);
        if(can_close && u >= 1) res = max(res, dp[u][1]);
    }
    return res;
}

int main(){
    FAST_IO

    cin >> n >> k;
    cin >> s;

    int min_p = 0;
    for(int i = 0; i < n; i++){
        p[i + 1] = p[i] + (s[i] == '(' ? 1 : -1);
        if(i + 1 < n) min_p = min(min_p, p[i + 1]);
    }

    if(p[n] != 0){
        cout << 0 << '\n';
        return 0;
    }

    int res = 0;
    for(int i = 0; i < n; i++)
        if(p[i] == min_p) res++;

    if(k == 0){
        cout << res << '\n';
        return 0;
    }

    for(int i = 0; i <= 2 * k; i++)          // sửa: bắt đầu từ 0
        res = max(res, solve(min_p - i, -2));

    for(int i = 1; i <= 2 * k; i++){
        if(min_p + i > 0) break;
        res = max(res, solve(min_p + i, 2));
    }

    cout << res << '\n';
}