#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task ""

const int MAXN = 1000005;
int n;
int a[MAXN], comp[MAXN], tin[MAXN], low[MAXN], sub[MAXN], par[MAXN], csz[MAXN], it[MAXN], st[MAXN];
int dx[4] = {0, 0, 1, -1};
int dy[4] = {1, -1, 0, 0};

int nb(int v, int d){
    int i = v / n + dx[d];
    int j = v % n + dy[d];
    if(i < 0 || j < 0 || i >= n || j >= n) return -1;
    return i * n + j;
}

int piece(int q, int u, int &key){
    int cut = 0, f = -1;
    for(int d = 0; d < 4; d++){
        int c = nb(q, d);
        if(c == -1 || a[c] != a[q] || par[c] != q) continue;
        if(low[c] >= tin[q]){
            cut += sub[c];
            if(tin[c] <= tin[u] && tin[u] < tin[c] + sub[c]){
                f = c;
            } 
        } 
    }
    if(f != -1){
        key = f;
        return sub[f];
    }

    key = -1;
    return csz[comp[q]] - 1 - cut;
}

ll f(int p, int q){
    int y = a[q];
    ll sum = 1;
    pair<int,int> seen[4];
    int cnt = 0;

    for(int d = 0; d < 4; d++){
        int u = nb(p, d);
        if(u == -1 || u == q || a[u] != y) continue;
        int key, sz;
        if(comp[u] == comp[q]) sz = piece(q, u, key);
        else{
            sz = csz[comp[u]];
            key = -2;
        }
        pair<int,int> id = {comp[u], key};
        bool dup = 0;
        for(int k = 0; k < cnt; k++){
            if(seen[k] == id) dup = 1;
        }
        if(dup) continue;

        seen[cnt++] = id;
        sum += sz;
    }

    return sum;
}

ll solve(int p, int q){
    if(a[p] == a[q]) return 0;
    return f(p, q) * f(q, p);
}

int main(){
    FAST_IO

    cin >> n;

    ll N = 1LL * n * n;
    for(int i = 0; i < N; i++){
        cin >> a[i];
    }

    fill(comp, comp + N, -1);
    fill(par, par + N, -1);
    
    int cc = 0, timer = 0;
    for(int s = 0; s < N; s++){
        if(comp[s] != -1) continue;
        int top = 0;
        comp[s] = cc;
        par[s] = -1;
        tin[s] = low[s] = timer++;
        sub[s] = 1;
        st[top++] = s;
        while(top > 0){
            int v = st[top - 1];
            if(it[v] < 4){
                int u = nb(v, it[v]++);
                if(u == -1 || a[u] != a[v]) continue;
                if(comp[u] == -1){
                    comp[u] = cc;
                    par[u] = v;
                    tin[u] = low[u] = timer++;
                    sub[u] = 1;
                    st[top++] = u;
                }
                else if(u != par[v]){
                    low[v] = min(low[v], tin[u]);
                }
            }
            else{
                top--;
                int pa = par[v];
                if(pa != -1){
                    low[pa] = min(low[pa], low[v]);
                    sub[pa] += sub[v];
                }
                else{
                    csz[cc] = sub[v];
                }
            }
        }
        cc++;
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j + 1 < n; j++){
            cout << solve(i * n + j, i * n + j + 1) << ' ';
        }
        cout << '\n';
    }

    for(int i = 0; i + 1 < n; i++){
        for(int j = 0; j < n; j++){
            cout<< solve(i * n + j, (i + 1) * n + j) << ' ';
        }
        cout << '\n';
    }

    return 0;
}