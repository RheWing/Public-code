#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const ll INF = LLONG_MAX;
int n, m;
ll p;
vector<pair<int, int>> adj[200005];
ll dist[200005];
priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;

int main(){
    FAST_IO

    cin >> n >> m >> p;

    for(int i = 1; i <= m; i++){
        int u, v, w;
        cin >> u >> v >> w;
        u--;
        v--;
        adj[u * 2].push_back({v * 2 + 1, w});
        adj[v * 2 + 1].push_back({u * 2, w});
    }

    for(int i = 0; i < 2 * n; i++) dist[i] = INF;

    dist[0] = 0;
    pq.push({0, 0});

    while(!pq.empty()){
        ll d = pq.top().first;
        int s = pq.top().second;
        pq.pop();

        if(d > dist[s]) continue;

        int t = s ^ 1;
        if(dist[t] > d + p){
            dist[t] = d + p;
            pq.push({dist[t], t});
        }

        for(int i = 0; i < (int)adj[s].size(); i++){
            int to = adj[s][i].first;
            int w = adj[s][i].second;

            if(dist[to] > d + w){
                dist[to] = d + w;
                pq.push({dist[to], to});
            }
        }
    }

    ll res = min(dist[(n - 1) * 2], dist[(n - 1) * 2 + 1]);
    
    if(res >= INF) cout << -1 << '\n';
    else cout << res << '\n';

    return 0;
}