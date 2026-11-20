#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const int MAXN = 1000005;

int n;
ll D, S;
vector<int> idx[MAXN];
vector<pair<int,int>> res;
bool vis[MAXN];

ll fdiv(ll a, ll b) {
    return a / b - ((a % b != 0) && (a < 0));
}

ll cdiv(ll a, ll b) {
    return -fdiv(-a, b);
}

ll cntOf(ll v) {
    if (v < 1 || v > 1000000) return 0;
    return (ll)idx[v].size();
}

int take(int v) {
    int t = idx[v].back();
    idx[v].pop_back();
    return t;
}

void pairUp(ll a, ll b, ll t) {
    while (t--) {
        int x = take(a);
        int y = take(b);
        res.push_back({x, y});
    }
}

void fail() {
    cout << -1 << '\n';
    exit(0);
}

int main() {
    FAST_IO

    cin >> n >> D >> S;

    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        idx[a].push_back(i);
    }

    if (D == 0) {
        for (ll x = 1; x <= 1000000; x++) {
            ll y = S - x;

            if (y >= 1 && y <= 1000000 && y < x) continue;

            if (y >= 1 && y <= 1000000 && y > x) {
                if (cntOf(x) % 2 == 1) {
                    if (cntOf(y) == 0) fail();
                    pairUp(x, y, 1);
                }

                if (cntOf(y) % 2 == 1) fail();

                while (!idx[x].empty()) pairUp(x, x, 1);
                while (!idx[y].empty()) pairUp(y, y, 1);
            } else {
                if (cntOf(x) % 2 == 1) fail();

                while (!idx[x].empty()) pairUp(x, x, 1);
            }
        }
    } else {
        for (ll v = 1; v <= 1000000; v++) {
            if (idx[v].empty() || vis[v]) continue;

            ll lo = cdiv(1 - v, D);
            ll hi = fdiv(1000000 - v, D);

            ll L, R, s = 0;
            bool fold = ((S - 2 * v) % D == 0);

            if (fold) {
                s = (S - 2 * v) / D;
                L = min(lo, s - hi);
                R = fdiv(s, 2);
            } else {
                L = min(lo, cdiv(S - v - 1000000, D));
                R = max(hi, fdiv(S - v - 1, D));
            }

            for (ll k = L; k <= R; k++) {
                ll u = v + k * D;
                ll w = S - u;

                if (u >= 1 && u <= 1000000) vis[u] = 1;
                if (w >= 1 && w <= 1000000) vis[w] = 1;

                if (fold && 2 * k == s) {
                    if (cntOf(u) % 2 == 1) fail();

                    while (!idx[u].empty()) pairUp(u, u, 1);
                    continue;
                }

                ll m = min(cntOf(u), cntOf(w));

                if (m > 0) pairUp(u, w, m);

                ll p = cntOf(u);
                ll q = cntOf(w);

                if (p > 0) {
                    ll a = u + D;

                    if (cntOf(a) < p) fail();

                    pairUp(u, a, p);
                }

                if (q > 0) {
                    ll b = w - D;

                    if (cntOf(b) < q) fail();

                    pairUp(w, b, q);
                }
            }
        }
    }

    if ((int)res.size() * 2 != n) fail();

    for (auto pr : res) {
        cout << pr.first << " " << pr.second << '\n';
    }

    return 0;
}
