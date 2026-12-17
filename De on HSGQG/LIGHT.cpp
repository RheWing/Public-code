
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task "LIGHT"

const int N = 1e5 + 5;

ll n;
int q;
vector<int> X, Y;

int main(){
    FAST_IO
    FILE_IO

    cin >> n >> q;

    bool allone = 1;

    for(int i = 0; i < q; i++){
        int x, y;
        cin >> x >> y;

        X.push_back(x);
        Y.push_back(y);

        if(x != 1) allone = 0;
    }

    if(allone){
        set<ll> s;
        multiset<ll> g;

        for(int i = 0; i < q; i++){
            ll y = Y[i];

            auto it = s.find(y);

            if(it != s.end()){
                auto nx = next(it);

                bool hn = (nx != s.end());
                bool hp = (it != s.begin());

                ll p = hp ? *prev(it) : 0;
                ll nv = hn ? *nx : 0;

                if(hp) g.erase(g.find(y - p));
                if(hn) g.erase(g.find(nv - y));
                if(hp && hn) g.insert(nv - p);

                s.erase(it);
            }
            else{
                auto nx = s.lower_bound(y);

                bool hn = (nx != s.end());
                bool hp = (nx != s.begin());

                ll p = hp ? *prev(nx) : 0;
                ll nv = hn ? *nx : 0;

                if(hp && hn) g.erase(g.find(nv - p));
                if(hp) g.insert(y - p);
                if(hn) g.insert(nv - y);

                s.insert(y);
            }

            cout << (g.empty() ? -1 : *g.begin()) << "\n";
        }

        return 0;
    }

    vector<ll> ys(Y.begin(), Y.end());

    sort(ALL(ys));
    ys.erase(unique(ALL(ys)), ys.end());

    int m = ys.size();

    vector<int> mask(m, 0);

    for(int i = 0; i < q; i++){
        int p = lower_bound(ALL(ys), Y[i]) - ys.begin();

        mask[p] ^= MASK(X[i] - 1);

        ll best = LLONG_MAX;
        int pm = 0;
        ll py = 0;

        for(int j = 0; j < m; j++){
            int mk = mask[j];

            if(!mk) continue;

            if(mk == 3) best = min(best, 1LL);

            if(pm){
                for(int a = 0; a < 2; a++){
                    if(!BIT(pm, a)) continue;

                    for(int b = 0; b < 2; b++){
                        if(!BIT(mk, b)) continue;

                        best = min(best, (ll)abs(a - b) + ys[j] - py);
                    }
                }
            }

            pm = mk;
            py = ys[j];
        }

        cout << (best == LLONG_MAX ? -1 : best) << "\n";
    }

    return 0;
}
