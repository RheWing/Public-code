#include <bits/stdc++.h>
#define ll long long
using namespace std;
typedef pair<ll, int> pli;

const ll INF = (ll)4e18;
const int N = 2e5 + 5;

int n, k;
int C[N], P[N], A[N], B[N];
int order[N], S[N], mx[4 * N];
int nxt[N];
ll D[N], G[N];

bool cmp(int a, int b){
    return A[a] < A[b];
}

void build(int id, int l, int r){
    if (l == r) {
        mx[id] = B[order[l]];
        return;
    }
    int m = (l + r) / 2;
    build(2 * id, l, m);
    build(2 * id + 1, m + 1, r);
    mx[id] = max(mx[2 * id], mx[2 * id + 1]);
}

void upd(int id, int l, int r, int p){
    if (l == r) {
        mx[id] = -1;
        return;
    }
    int m = (l + r) / 2;
    if (p <= m) upd(2 * id, l, m, p);
    else upd(2 * id + 1, m + 1, r, p);
    mx[id] = max(mx[2 * id], mx[2 * id + 1]);
}

int query(int id, int l, int r, int qr, int x){
    if (l > qr || mx[id] < x) return -1;
    if (l == r) return l;
    int m = (l + r) / 2;
    int res = query(2 * id, l, m, qr, x);
    if (res != -1) return res;
    return query(2 * id + 1, m + 1, r, qr, x);
}

int fnd(int x){
    int r = x;
    while (nxt[r] != r) r = nxt[r];
    while (nxt[x] != r) {
        int t = nxt[x];
        nxt[x] = r;
        x = t;
    }
    return r;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    freopen("BONUS.INP", "r", stdin);
    freopen("BONUS.OUT", "w", stdout);

    cin >> n >> k;

    vector<vector<int>> byC(n + 2);
    for (int i = 0; i < k; i++) {
        cin >> C[i] >> P[i] >> A[i] >> B[i];
        byC[C[i]].push_back(i);
    }

    fill(D, D + n + 2, INF);

    for (int i = 0; i <= n + 2; i++) nxt[i] = i;

    priority_queue<pli, vector<pli>, greater<pli>> pq;

    D[1] = 0;
    nxt[1] = 2;

    for (int i = 0; i < (int)byC[1].size(); i++) {
        int t = byC[1][i];
        pq.push({P[t], t});
    }

    while (!pq.empty()) {
        pli cur = pq.top();
        pq.pop();
        ll v = cur.first;
        int j = cur.second;
        int x = fnd(A[j]);
        while (x <= B[j]) {
            D[x] = v;
            nxt[x] = x + 1;
            for (int i = 0; i < (int)byC[x].size(); i++) {
                int t = byC[x][i];
                pq.push({v + P[t], t});
            }
            x = fnd(x + 1);
        }
    }

    for (int i = 0; i < k; i++) {
        order[i] = i;
        G[i] = INF;
    }

    sort(order, order + k, cmp);

    for (int i = 0; i < k; i++) {
        S[i] = A[order[i]];
    }

    build(1, 0, k - 1);

    vector<char> done(k, 0), wset(n + 2, 0);

    while (!pq.empty()) pq.pop();
    for (int i = 0; i < k; i++) {
        if (B[i] >= n) {
            G[i] = P[i];
            pq.push({G[i], i});
        }
    }

    while (!pq.empty()) {
        pli cur = pq.top();
        pq.pop();
        ll g = cur.first;
        int j = cur.second;
        if (done[j]) continue;
        done[j] = 1;
        int x = C[j];
        if (wset[x]) continue;
        wset[x] = 1;
        int cnt = upper_bound(S, S + k, x) - S;
        while (cnt > 0) {
            int idx = query(1, 0, k - 1, cnt - 1, x);
            if (idx < 0) break;
            int t = order[idx];
            upd(1, 0, k - 1, idx);
            ll cand = g + P[t];
            if (cand < G[t]) {
                G[t] = cand;
                pq.push({cand, t});
            }
        }
    }

    for (int i = 0; i < k; i++) {
        ll res = D[n];
        if (D[C[i]] < INF && G[i] < INF) {
            res = min(res, D[C[i]] + G[i] - P[i]);
        }
        cout << (res >= INF ? -1 : res) << '\n';
    }

    return 0;
}
