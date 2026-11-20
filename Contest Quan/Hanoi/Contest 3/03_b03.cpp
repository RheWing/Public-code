#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define FOR(i, a, b) for(int i = (a); i <= (b); i++)
#define FORD(i, a, b) for(int i = (a); i >= (b); i--)
#define REP(i, n) for(int i = 0; i < (n); i++)
#define ALL(v) (v).begin(), (v).end()
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const int MAXN = 200005;

struct Frame{
    int u, idx;
    bool keep;
};

int n, L, R;
vector<int> adj[MAXN], ch[MAXN];
int a[MAXN], par[MAXN], sz[MAXN], heavy[MAXN];
int tin[MAXN], tout[MAXN], ord[MAXN], d[MAXN];
ll res[MAXN], cur = 0;

struct BIT {
    vector<int> t;
    int n;

    void init(int _n) {
        n = _n;
        t.assign(n + 1, 0);
    }

    void add(int i, int v) {
        for(; i <= n; i += i & -i) t[i] += v;
    }

    int sum(int i) {
        if(i > n) i = n;
        int s = 0;
        for(; i > 0; i -= i & -i) s += t[i];
        return s;
    }

    int range(int l, int r) {
        l = max(l, 1);
        r = min(r, n);
        if(l > r) return 0;
        return sum(r) - sum(l - 1);
    }
} bit, cnt;

ll query(int x) {
    int v = d[x];
    if(L == 0) return cnt.range(v - R, v + R);
    return 1LL * cnt.range(v + L, v + R) + cnt.range(v - R, v - L);
}

int main() {
    FAST_IO

    cin >> n >> L >> R;

    vector<int> vals(n + 1);
    FOR(i, 1, n) cin >> vals[i];

    vector<int> tmp;
    FOR(i, 1, n) tmp.push_back(vals[i]);

    sort(ALL(tmp));
    tmp.erase(unique(ALL(tmp)), tmp.end());

    FOR(i, 1, n) {
        a[i] = lower_bound(ALL(tmp), vals[i]) - tmp.begin();
    }

    FOR(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int timer = 0;
    vector<int> st, it(n + 1, 0);

    st.push_back(1);
    par[1] = 0;
    tin[1] = ++timer;
    ord[timer] = 1;

    while(!st.empty()) {
        int u = st.back();

        if(it[u] < (int)adj[u].size()) {
            int v = adj[u][it[u]++];
            if(v == par[u]) continue;
            par[v] = u;
            ch[u].push_back(v);
            tin[v] = ++timer;
            ord[timer] = v;
            st.push_back(v);
        } else {
            tout[u] = timer;
            sz[u] = tout[u] - tin[u] + 1;
            st.pop_back();
        }
    }

    FOR(u, 1, n) {
        heavy[u] = 0;
        for(int c : ch[u]) {
            if(!heavy[u] || sz[c] > sz[heavy[u]]) {
                heavy[u] = c;
            }
        }
    }

    bit.init(n);
    vector<vector<int>> at(n + 1);
    FOR(u, 1, n) at[tout[u]].push_back(u);
    vector<int> last(n + 1, 0);

    FOR(i, 1, n) {
        int val = a[ord[i]];
        if(last[val]) bit.add(last[val], -1);
        bit.add(i, 1);
        last[val] = i;
        for(int u : at[i]) {
            d[u] = bit.sum(i) - bit.sum(tin[u] - 1);
        }
    }

    cnt.init(n);
    for(int u = 1; u <= n; u++) {
        if(heavy[u]) {
            auto p = find(ALL(ch[u]), heavy[u]);
            iter_swap(p, ch[u].end() - 1);
        }
    }

    vector<Frame> stk;
    stk.push_back({1, 0, true});

    while(!stk.empty()) {
        Frame &f = stk.back();
        int u = f.u;

        if(f.idx < (int)ch[u].size()) {
            int c = ch[u][f.idx++];
            stk.push_back({c, 0, c == heavy[u]});
            continue;
        }

        for(int c : ch[u]) {
            if(c == heavy[u]) continue;

            FOR(i, tin[c], tout[c]) {
                int x = ord[i];
                cur += query(x);
                cnt.add(d[x], 1);
            }
        }

        cur += query(u);
        cnt.add(d[u], 1);

        res[u] = cur;

        if(!f.keep) {
            FOR(i, tin[u], tout[u]) {
                cnt.add(d[ord[i]], -1);
            }
            cur = 0;
        }

        stk.pop_back();
    }

    FOR(i, 1, n) {
        cout << res[i] << ' ';
    }

    return 0;
}
