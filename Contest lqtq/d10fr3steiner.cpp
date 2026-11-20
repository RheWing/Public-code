#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task ""

typedef vector<pair<char, ll>> Path;

Path get(ll p, ll q){
    Path res;
    while(p >= 2 || q >= 2){
        if(p > q){
            int x = (p - 1) / q;
            if(x > 0) res.push_back({'R', x});
            p = p % q;
        }
        else{
            int y = (q - 1) / p;
            if(y > 0) res.push_back({'L', y});
            q = q % p;
        }
    }
    return res;
}

ll dep(const Path &a){
    ll d = 0;
    for(auto &e : a) d += e.second;
    return d;
}

ll solve(const Path &a, const Path &b){
    ll res = 0;
    int n = min(a.size(), b.size());
    for(int i = 0; i < n; i++){
        if(a[i].first != b[i].first) break;
        res += min(a[i].second, b[i].second);
        if(a[i].second != b[i].second) break;
    }
    return res;
}

int main(){
    FAST_IO

    int x1, y1, x2, y2, x3, y3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    Path p1 = get(x1, y1);
    Path p2 = get(x2, y2);
    Path p3 = get(x3, y3);

    cout << dep(p1) + dep(p2) + dep(p3) - solve(p1, p2) - solve(p2, p3) - solve(p1, p3);

    return 0;
}