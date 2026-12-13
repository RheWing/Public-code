
#include <bits/stdc++.h>
using namespace std;
#define ll long long

const int N = 200005;

struct Top3 {
    int v[3] = {0, 0, 0};
    int id[3] = {-1, -1, -1};
    void add(int val, int i) {
        for (int t = 0; t < 3; t++) {
            if (val > v[t]) {
                for (int j = 2; j > t; j--) {
                    v[j] = v[j - 1];
                    id[j] = id[j - 1];
                }
                v[t] = val;
                id[t] = i;
                return;
            }
        }
    }
};

struct Top2 {
    int v[2] = {0, 0};
    int id[2] = {-1, -1};
    void add(int val, int i) {
        for (int t = 0; t < 2; t++) {
            if (val > v[t]) {
                for (int j = 1; j > t; j--) {
                    v[j] = v[j - 1];
                    id[j] = id[j - 1];
                }
                v[t] = val;
                id[t] = i;
                return;
            }
        }
    }
};

int n;
vector<int> adj[N];
int par[N], dh[N], dd[N], uh[N], ud[N];
vector<int> order;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    freopen("TSKX.INP", "r", stdin);
    freopen("TSKX.OUT", "w", stdout);

    cin >> n;

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    order.push_back(1);

    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];

        for (int v : adj[u]) {
            if (v == par[u]) continue;

            par[v] = u;
            order.push_back(v);
        }
    }

    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];

        int a = 0, b = 0, mx = 0;

        for (int v : adj[u]) {
            if (v == par[u]) continue;

            int h = dh[v] + 1;

            if (h > a) {
                b = a;
                a = h;
            }
            else if (h > b) {
                b = h;
            }

            mx = max(mx, dd[v]);
        }

        dh[u] = a;
        dd[u] = max(a + b, mx);
    }

    for (int u : order) {
        Top3 H;
        Top2 D;

        for (int v : adj[u]) {
            if (v == par[u]) continue;

            H.add(dh[v] + 1, v);
            D.add(dd[v], v);
        }

        if (u != 1) {
            H.add(uh[u] + 1, par[u]);
            D.add(ud[u], par[u]);
        }

        for (int v : adj[u]) {
            if (v == par[u]) continue;

            int a = 0, b = 0;
            int cnt = 0, mx = 0;

            for (int i = 0; i < 3; i++) {
                if (H.id[i] == v) continue;

                if (cnt == 0) a = H.v[i];
                else if (cnt == 1) b = H.v[i];

                cnt++;
            }

            for (int i = 0; i < 2; i++) {
                if (D.id[i] == v) continue;

                mx = D.v[i];
                break;
            }

            uh[v] = a;
            ud[v] = max(a + b, mx);
        }
    }

    int res = 0;

    for (int u = 1; u <= n; u++) {
        int sum = 0;

        for (int v : adj[u]) {
            if (v == par[u]) {
                sum += 1 + (ud[u] & 1);
            }
            else {
                sum += 1 + (dd[v] & 1);
            }
        }

        res = max(res, sum);
    }

    cout << res << '\n';

    return 0;
}
