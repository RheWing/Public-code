#include <bits/stdc++.h>
using namespace std;
#define ll long long

const int N = 1e5 + 5;

int n, m, OFF;
vector<int> adj[N], to;
int par[N], sz[N], pos[N], S[2 * N], W[2 * N];
int p2[N], s2[N], mx[N], d[N], a[N], inE[N];
int Lf[2 * N], Rt[2 * N];
bool removed[N];
ll cnt[N];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    freopen("TTDCD.INP", "r", stdin);
    freopen("TTDCD.OUT", "w", stdout);

    cin >> n;

    m = 2 * (n - 1);
    to.resize(m);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        to[2 * i] = v;
        to[2 * i + 1] = u;
        adj[u].push_back(2 * i);
        adj[v].push_back(2 * i + 1);
    }

    vector<int> order = {1};
    for (int i = 0; i < (int)order.size(); i++) {
        int x = order[i];
        for (int e : adj[x]) {
            int y = to[e];
            if (y == par[x]) continue;
            par[y] = x;
            order.push_back(y);
        }
    }

    fill(sz + 1, sz + n + 1, 1);
    for (int i = n - 1; i > 0; i--) {
        int x = order[i];
        sz[par[x]] += sz[x];
    }

    for (int e = 0; e < m; e++) {
        int y = to[e];
        int x = to[e ^ 1];
        S[e] = (par[y] == x ? sz[y] : n - sz[x]);
    }

    for (int x = 1; x <= n; x++) {
        int run = 1;
        for (int i = 0; i < (int)adj[x].size(); i++) {
            int e = adj[x][i];
            pos[e] = i;
            W[e] = run;
            run += S[e];
        }
    }

    OFF = n + 1;
    vector<int> stk = {1}, ord;
    while (!stk.empty()) {
        int s = stk.back();
        stk.pop_back();
        ord.assign(1, s);
        p2[s] = 0;

        for (int i = 0; i < (int)ord.size(); i++) {
            int x = ord[i];
            for (int e : adj[x]) {
                int y = to[e];
                if (removed[y] || y == p2[x]) continue;
                p2[y] = x;
                ord.push_back(y);
            }
        }

        int tot = ord.size();
        for (int x : ord) {
            s2[x] = 1;
            mx[x] = 0;
        }

        for (int i = tot - 1; i >= 1; i--) {
            int x = ord[i];
            s2[p2[x]] += s2[x];
            mx[p2[x]] = max(mx[p2[x]], s2[x]);
        }

        int c = s;
        for (int x : ord) {
            if (max(mx[x], tot - s2[x]) * 2 <= tot) {
                c = x;
                break;
            }
        }

        cnt[c] += (c == 1);
        vector<vector<int>> br;
        vector<int> bsz;

        for (int e : adj[c]) {
            int u = to[e];
            if (removed[u]) continue;
            vector<int> lst;
            d[u] = 1 + W[e];
            a[u] = 1 + W[e ^ 1];
            inE[u] = e;

            vector<int> st2 = {u};
            while (!st2.empty()) {
                int x = st2.back();
                st2.pop_back();
                lst.push_back(x);
                int qe = inE[x] ^ 1;

                for (int f : adj[x]) {
                    int y = to[f];
                    if (f == qe || removed[y]) continue;
                    d[y] = d[x] + W[f] - (pos[qe] < pos[f] ? S[qe] : 0);
                    a[y] = a[x] + W[f ^ 1] - (pos[f] < pos[qe] ? S[f] : 0);
                    inE[y] = f;
                    st2.push_back(y);
                }
            }
            br.push_back(lst);
            bsz.push_back(S[e]);
        }

        for (auto &lst : br) {
            for (int v : lst) {
                if (d[v] == v) cnt[c]++;
                Rt[v - d[v] + 1 + OFF]++;
            }
        }

        for (int i = 0; i < (int)br.size(); i++) {
            for (int v : br[i]) {
                Rt[v - d[v] + 1 + OFF]--;
            }
            for (int r : br[i]) {
                cnt[r] += Lf[a[r] + OFF];
                cnt[r] += Rt[a[r] - bsz[i] + OFF];
                cnt[r] += (a[r] == c);
            }
            for (int v : br[i]) {
                Lf[v - d[v] + 1 + OFF]++;
            }
        }

        for (auto &lst : br) {
            for (int v : lst) {
                int k = v - d[v] + 1 + OFF;
                Lf[k] = 0;
                Rt[k] = 0;
            }
        }

        removed[c] = 1;
        for (int e : adj[c]) {
            int u = to[e];
            if (!removed[u]) stk.push_back(u);
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << cnt[i] << (i < n ? ' ' : '\n');
    }

    return 0;
}
