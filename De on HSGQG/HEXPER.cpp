#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) v.begin(),v.end()
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task "HEXPER"

const ll MOD = 1000000007;

int n;

int main(){
    FAST_IO
    FILE_IO

    cin >> n;

    vector<int> A(n), B(n), vals = {0};

    for(int i = 0; i < n; i++){
        int l, r;
        cin >> l >> r;

        A[i] = 2 * l + 1;
        B[i] = 2 * r - 1;

        vals.push_back(A[i]);
    }

    sort(ALL(vals));
    vals.erase(unique(ALL(vals)), vals.end());

    int S = vals.size();

    vector<int> len(S, -1), nlen;
    vector<ll> cnt(S, 0), ncnt;

    len[0] = 0;
    cnt[0] = 1;

    for(int i = 0; i < n; i++){
        int ai = lower_bound(ALL(vals), A[i]) - vals.begin();

        nlen = len;
        ncnt = cnt;

        for(int j = 0; j < S; j++){
            if(len[j] < 0) continue;
            if(vals[j] > B[i]) break;

            int t = max(j, ai);
            int nl = len[j] + 1;

            if(nl > nlen[t]){
                nlen[t] = nl;
                ncnt[t] = cnt[j];
            }
            else if(nl == nlen[t]){
                ncnt[t] = (ncnt[t] + cnt[j]) % MOD;
            }
        }

        len.swap(nlen);
        cnt.swap(ncnt);
    }

    int K = -1;
    ll ways = 0;

    for(int i = 0; i < S; i++){
        if(len[i] < 0) continue;

        if(len[i] > K){
            K = len[i];
            ways = cnt[i] % MOD;
        }
        else if(len[i] == K){
            ways = (ways + cnt[i]) % MOD;
        }
    }

    cout << K << "\n" << ways;

    return 0;
}
