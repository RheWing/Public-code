#include<bits/stdc++.h>
#define ll long long

using namespace std;

const int MAXN = 1e5 + 5;
int n;
ll t;
ll a[MAXN];
int b[MAXN];

void solve_sub_1(){
    for(int mask = 0; mask < (1 << n); mask++){
        int x = n;
        while(x >= 1){
            if(b[x] == 0){
                b[x] = 1;
                int y = x + 1;
                while(y <= n){
                    b[y] = 0;
                    y++;
                }
                break;
            }
            x--;
        }

        ll res = 0;
        for(int k = 1; k <= n; k++){
            if(b[k] == 0) res = res | a[k];
            else res = res & a[k];
        }
        
        if(res == t){
            cout << "YES" << '\n';
            return;
        }
    }
    cout << "NO" << '\n';
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    freopen("BAI1.INP", "r", stdin);
    freopen("BAI1.OUT", "w", stdout);

    int q; cin >> q;
    while(q--){
        cin >> n >> t;
        for(int i = 1; i <= n; i++){
            cin >> a[i];
        }

        if(n <= 10) solve_sub_1();
        else cout << "NO" << '\n';
        fill(b + 1, b + n + 1, 0);
    }

    return 0;
}