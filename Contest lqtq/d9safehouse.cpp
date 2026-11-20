#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const ll INF = 1e18;

int N, M, K;

struct Edge {
    int to;
    ll w;
};

int is_valid(int mask) {
    int a = __builtin_popcount(mask & ((1 << K) - 1));
    int b = __builtin_popcount(mask >> K);
    return a == b;
};

int main() {
    FAST_IO

    cin >> N >> M >> K;

    vector<vector<Edge>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int num_ter = 2 * K;
    vector<int> ter(num_ter);
    for (int i = 0; i < K; ++i) ter[i] = i + 1;
    for (int i = 0; i < K; ++i) ter[K + i] = N - K + 1 + i;

    int max_mask = 1 << num_ter;
    vector<vector<ll>> dp(max_mask, vector<ll>(N + 1, INF));

    for (int i = 0; i < num_ter; ++i) {
        dp[1 << i][ter[i]] = 0;
    }

    for (int mask = 1; mask < max_mask; mask++) {
        for (int sub = (mask - 1) & mask; sub > 0; sub = (sub - 1) & mask) {
            int rem = mask ^ sub;
            if (sub < rem) break;
            for (int u = 1; u <= N; ++u) {
                if (dp[sub][u] != INF && dp[rem][u] != INF) {
                    dp[mask][u] = min(dp[mask][u], dp[sub][u] + dp[rem][u]);
                }
            }
        }

        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
        for (int u = 1; u <= N; ++u) {
            if (dp[mask][u] != INF) {
                pq.push({dp[mask][u], u});
            }
        }

        while (!pq.empty()) {
            ll d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > dp[mask][u]) continue;

            for (auto& edge : adj[u]) {
                if (dp[mask][edge.to] > d + edge.w) {
                    dp[mask][edge.to] = d + edge.w;
                    pq.push({dp[mask][edge.to], edge.to});
                }
            }
        }
    }

    vector<ll> res(max_mask, INF);
    for (int mask = 1; mask < max_mask; mask++) {
        if (!is_valid(mask)) continue;

        for (int u = 1; u <= N; ++u) {
            res[mask] = min(res[mask], dp[mask][u]);
        }

        for (int sub = (mask - 1) & mask; sub > 0; sub = (sub - 1) & mask) {
            int rem = mask ^ sub;
            if (sub < rem) break;
            if (is_valid(sub) && res[sub] != INF && res[rem] != INF) {
                res[mask] = min(res[mask], res[sub] + res[rem]);
            }
        }
    }

    if (res[max_mask - 1] == INF) {
        cout << "No solution\n";
    } else {
        cout << res[max_mask - 1] << "\n";
    }

    return 0;
}
