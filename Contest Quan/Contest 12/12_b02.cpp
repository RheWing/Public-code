#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const int N = 1e5 + 5;

int n, m;
int d[N], c[N], p[N], mark_[N], stamp_ = 0;
int sz[N];
ll pw[N];

int find2(int x){
    while(d[x] != x){
        d[x] = d[d[x]];
        x = d[x];
    }
    return x;
}

int findc(int x){
    while(c[x] != x){
        c[x] = c[c[x]];
        x = c[x];
    }
    return x;
}

int up(int x){
    if(p[x]) return find2(p[x]);
    return 0;
}

void evert(int a){
    int cur = a, prev = 0;
    ll prevw = 0;

    while(cur){
        int nxt = up(cur);
        ll w = pw[cur];

        p[cur] = prev;
        pw[cur] = prevw;

        prev = cur;
        prevw = w;
        cur = nxt;
    }
}

int main(){
    FAST_IO

    cin >> n >> m;

    vector<array<ll, 3>> es(m);

    for(int i = 0; i < m; i++){
        cin >> es[i][1] >> es[i][2] >> es[i][0];
    }

    sort(ALL(es), [](const array<ll, 3>& a, const array<ll, 3>& b){
        return a[0] > b[0];
    });

    for(int i = 1; i <= n; i++){
        d[i] = c[i] = i;
        sz[i] = 1;
    }

    ll mx = -1, res = 0;

    for(auto e : es){
        ll w = e[0];
        int u = e[1], v = e[2];

        int a = find2(u), b = find2(v);

        if(a == b){
            mx = max(mx, w);
        }
        else{
            int ca = findc(u), cb = findc(v);

            if(ca != cb){
                if(sz[ca] > sz[cb]){
                    swap(ca, cb);
                    swap(a, b);
                }

                evert(a);

                p[a] = b;
                pw[a] = w;

                c[ca] = cb;
                sz[cb] += sz[ca];
            }
            else{
                stamp_++;

                int x = a, y = b, lca = 0;
                vector<int> px, py;

                while(true){
                    if(x){
                        if(mark_[x] == stamp_){
                            lca = x;
                            break;
                        }

                        mark_[x] = stamp_;
                        px.push_back(x);
                        x = up(x);
                    }

                    if(y){
                        if(mark_[y] == stamp_){
                            lca = y;
                            break;
                        }

                        mark_[y] = stamp_;
                        py.push_back(y);
                        y = up(y);
                    }
                }

                mx = max(mx, w);

                for(int node : px){
                    if(node == lca) break;

                    mx = max(mx, pw[node]);
                    d[node] = lca;
                }

                for(int node : py){
                    if(node == lca) break;

                    mx = max(mx, pw[node]);
                    d[node] = lca;
                }
            }
        }

        if(mx >= 0) res = max(res, w + mx);
    }

    cout << res;

    return 0;
}