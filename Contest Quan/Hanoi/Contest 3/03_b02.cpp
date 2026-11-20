
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define FOR(i, a, b) for(int i = (a); i <= (b); i++)
#define FORD(i, a, b) for(int i = (a); i >= (b); i--)
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const int MAXN = 200005;
const int MAXA = 200005;

int n, a[MAXN], par[MAXN];
ll T[MAXA], val[MAXN];
vector<int> adj[MAXN], order;
map<int, int> mp[MAXN];

int main() {
    FAST_IO

    cin >> n;
    FOR(i, 1, n - 1){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    FOR(i, 1, n){
        cin >> a[i];
        T[a[i]]++;
    }

    order.push_back(1);
    par[1] = -1;

    for(int i = 0; i < (int)order.size(); i++){
        int u = order[i];
        for(int v : adj[u]){
            if(v != par[u]){
                par[v] = u;
                order.push_back(v);
            }
        }
    }

    FOR(i, 1, n){
        mp[i][a[i]] = 1;
        val[i] = T[a[i]] - 1;
    }

    ll res = 0;

    FORD(i, n - 1, 1){
        int v = order[i];
        int p = par[v];

        res += val[v];

        if(mp[v].size() > mp[p].size()){
            swap(mp[v], mp[p]);
            swap(val[v], val[p]);
        }

        for(auto it : mp[v]){
            int c = it.first;
            int k = it.second;

            ll x = mp[p][c];
            val[p] -= x * (T[c] - x);

            x += k;
            val[p] += x * (T[c] - x);

            mp[p][c] = x;
        }

        mp[v].clear();
    }

    cout << res << '\n';

    return 0;
}
