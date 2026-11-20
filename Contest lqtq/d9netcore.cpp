#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task ""

const int MAXN = 2e5 + 5;
const int INF = 1e9;
int n, m;
vector<int> adj[MAXN];
int d1[MAXN], d2[MAXN], res[MAXN];

void bfs1(){
    queue<int> q;
    q.push(1);
    d1[1] = 0;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int v : adj[u]){
            if(d1[v] == INF){
                q.push(v);
                d1[v] = d1[u] + 1;
            }
        }
    }
}

void bfs2(){
    queue<int> q;
    q.push(2);
    d2[2] = 0;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int v : adj[u]){
            if(d2[v] == INF){
                q.push(v);
                d2[v] = d2[u] + 1;
            }
        }
    }
}

int main(){
    FAST_IO

    cin >> n >> m;

    for(int i = 1; i <= m; i++){
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for(int i = 1; i <= n; i++){
        d1[i] = INF;
        d2[i] = INF;
    }

    bfs1();
    bfs2();
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    for(int i = 1; i <= n; i++){
        if(d1[i] != INF && d2[i] != INF){
            res[i] = d1[i] + d2[i];
            pq.push({res[i], i});
        }
    }
    
    while(!pq.empty()){
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if(d > res[u]) continue;
        for(int v : adj[u]){
            if(res[v] > res[u] + 1){
                res[v] = res[u] + 1;
                pq.push({res[v], v});
            }
        }
    }

    for(int i = 3; i <= n; i++){
        if(res[i] == INF) cout << -1 << ' ';
        else cout << res[i] << ' ';
    }
    return 0;
}