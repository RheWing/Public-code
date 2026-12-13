
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

struct E{
    int u, v;
    ll w;

    bool operator < (const E &other) const{
        return w < other.w;
    }
};

const int N = 205;

int n, m;
int par[N];
vector<E> mst, nxt;

int fnd(int i){
    while(par[i] != i){
        par[i] = par[par[i]];
        i = par[i];
    }
    return i;
}

bool uni(int u, int v){
    int ru = fnd(u);
    int rv = fnd(v);

    if(ru != rv){
        par[ru] = rv;
        return 1;
    }
    return 0;
}

int main(){
    FAST_IO

    cin >> n >> m;

    ll res = 0;
    bool full = (n == 1);

    while(m--){
        int u, v;
        ll w;
        cin >> u >> v >> w;

        bool useless = (u == v) || (full && mst.empty()) || (full && w >= mst.back().w);

        if(!useless){
            E e = {u, v, w};

            mst.insert(upper_bound(mst.begin(), mst.end(), e), e);

            for(int i = 1; i <= n; i++) par[i] = i;

            nxt.clear();
            res = 0;

            for(auto e : mst){
                if(uni(e.u, e.v)){
                    res += e.w;
                    nxt.push_back(e);
                }
            }

            mst.swap(nxt);
            full = ((int)mst.size() == n - 1);
        }

        if(full) cout << res << '\n';
        else cout << 123456789 << '\n';
    }

    return 0;
}
