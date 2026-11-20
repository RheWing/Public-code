#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const int MAXN = 2e5 + 5;
int n, k, root;
bool a[MAXN];
int cnt[MAXN];
vector<int> adj[MAXN];
ll res = 0;

void dfs(int u, int p){
    cnt[u] = a[u] ? 1 : 0;
    for(int v : adj[u]){
        if(v != p){
            dfs(v, u);
            cnt[u] += cnt[v];
            if(cnt[v] > 0 && cnt[v] < k) res++;
        }
    }
}

int main(){
    FAST_IO

    cin >> n >> k;

    for(int i = 1; i <= k; i++){
        int x; cin >> x;
        a[x] = 1;
        root = x;
    }

    for(int i = 1; i < n; i++){
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs(root, 0);

    if(k <= 1) cout << 0 << '\n';
    else cout << res << '\n'; 

    return 0;
}