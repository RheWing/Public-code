
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task "CHALLENGE"

const int N = 1e5 + 5;

int n;
ll X, A[N];
vector<int> adj[N];
bool ok;

ll dfs(int u, int p){
    ll sum = 0;
    bool haschild = 0;

    for(int v : adj[u]){
        if(v == p) continue;
        haschild = 1;
        sum += dfs(v, u);
    }

    ll F = haschild ? 2 * A[u] - sum : A[u];

    if(F < 0 || F > min(A[u], A[p])) ok = 0;

    return F;
}

int main(){
    FAST_IO
    FILE_IO

    cin >> n >> X;

    for(int i = 0; i < n; i++) cin >> A[i];
    A[n] = X;

    for(int i = 1; i < n; i++){
        int u, v;
        cin >> u >> v;
        u--, v--;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int res = 0;

    for(int i = 0; i < n; i++){
        adj[i].push_back(n);
        adj[n].push_back(i);

        ok = 1;
        ll f = dfs(i, n);

        if(f != X) ok = 0;
        if(ok) res++;

        adj[i].pop_back();
        adj[n].pop_back();
    }

    cout << res;

    return 0;
}
