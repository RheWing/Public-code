#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const int MAXN = 1005;
const int MAXV = 1000005;

int m, n, q;
int a[MAXN][MAXN];   
int at[MAXN][MAXN];  
int P[MAXN][MAXN];   
int rx[MAXV], ry[MAXV];
int stampArr[MAXV];

int main(){
    FAST_IO

    cin >> m >> n;
    for(int i = 1; i <= m; i++){
        for(int j = 1; j <= n; j++){
            cin >> a[i][j];
            at[j][i] = a[i][j];
        }
    }

    for(int i = 1; i <= m; i++){
        for(int j = 1; j <= n; j++){
            int v = a[i][j];
            int isRep = 0;
            if(rx[v] == 0){
                rx[v] = i; ry[v] = j;
                isRep = 1;
            }
            P[i][j] = P[i-1][j] + P[i][j-1] - P[i-1][j-1] + isRep;
        }
    }

    cin >> q;
    for(int t = 1; t <= q; t++){
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        int ans = P[x2][y2] - P[x1-1][y2] - P[x2][y1-1] + P[x1-1][y1-1];

        auto check = [&](int v){
            if(stampArr[v] != t){
                stampArr[v] = t;
                if(!(rx[v] >= x1 && rx[v] <= x2 && ry[v] >= y1 && ry[v] <= y2)) ans++;
            }
        };

        if(x1 > 1){
            for(int y = y1; y <= y2; y++)
                if(a[x1][y] == a[x1-1][y]) check(a[x1][y]);
        }
        if(x2 < m){
            for(int y = y1; y <= y2; y++)
                if(a[x2][y] == a[x2+1][y]) check(a[x2][y]);
        }
        if(y1 > 1){
            for(int x = x1; x <= x2; x++)
                if(at[y1][x] == at[y1-1][x]) check(at[y1][x]);
        }
        if(y2 < n){
            for(int x = x1; x <= x2; x++)
                if(at[y2][x] == at[y2+1][x]) check(at[y2][x]);
        }

        cout << ans << '\n';
    }
    return 0;
}