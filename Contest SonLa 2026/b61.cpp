#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task ""

int n, m, k, q;
int nxt[505][505];

int findNext(int r, int c){
    while(nxt[r][c] != c){
        nxt[r][c] = nxt[r][nxt[r][c]]; 
        c = nxt[r][c];
    }
    return c;
}

int main(){
    FAST_IO

    cin >> n >> m >> k >> q;

    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m + 1; j++)
            nxt[i][j] = j;

    int res = 0;
    while(q--){
        int x, y;
        cin >> x >> y;

        if(res < n * m){
            for(int p = max(1, x - k); p <= min(n, x + k); p++){
                int d = k - abs(x - p);
                int l = max(1, y - d);
                int r = min(m, y + d);

                for(int c = findNext(p, l); c <= r; c = findNext(p, c)){
                    nxt[p][c] = c + 1;
                    res++;
                }
            }
        }
        cout << res << '\n';
    }
    return 0;
}