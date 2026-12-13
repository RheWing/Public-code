#include<bits/stdc++.h>
#define ll long long
using namespace std;

const int MAXK = 1e4 + 5;
int n, k;
vector<pair<ll,ll>> a(MAXK);
vector<ll> A(MAXK), Bv(MAXK), bs(MAXK);
ll B = 0;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    freopen("TPTMDT.INP", "r", stdin);
    freopen("TPTMDT.OUT", "w", stdout);

    cin >> n >> k;

    for(int i = 1; i <= k; i++){
        ll s, t; cin >> s >> t;
        a[i] = {min(s, t), max(s, t)};
        B += a[i].second - a[i].first;
    }

    sort(a.begin() + 1, a.begin() + k + 1);
    for(int i = 1; i <= k; i++){
        A[i] = a[i].first;
        Bv[i] = a[i].second;
        bs[i] = Bv[i];
    }

    sort(bs.begin() + 1, bs.begin() + k + 1);
    vector<int> m(k + 1), lo(k + 1), hi(k + 1);
    for(int i = 1; i <= k; i++){
        m[i] = upper_bound(bs.begin() + 1, bs.begin() + k + 1, Bv[i]) - bs.begin();
        lo[i] = hi[i] = m[i];
    }
    vector<ll> coef(k + 2), cons(k + 2);
    ll best = 0;
    for(int xi = 1; xi <= k; xi++){
        ll x = A[xi];
        fill(coef.begin(), coef.end(), 0);
        fill(cons.begin(), cons.end(), 0);
        for(int i = 1; i <= k; i++){
            ll h = Bv[i] - A[i] - 1 - llabs(A[i] - x);
            if(h <= 0) continue;
            while(lo[i] > 1 && bs[lo[i] - 1] > Bv[i] - h) lo[i]--;
            while(lo[i] <= k && bs[lo[i]] <= Bv[i] - h) lo[i]++;
            while(hi[i] > m[i] && bs[hi[i] - 1] >= Bv[i] + h) hi[i]--;
            while(hi[i] <= k && bs[hi[i]] < Bv[i] + h) hi[i]++;
            coef[lo[i]] += 1; 
            coef[m[i]] -= 1;
            cons[lo[i]] += h - Bv[i]; 
            cons[m[i]] -= h - Bv[i];
            coef[m[i]] -= 1; 
            coef[hi[i]] += 1;
            cons[m[i]] += h + Bv[i]; 
            cons[hi[i]] -= h + Bv[i];
        }
        ll cf = 0, cs = 0;
        for(int t = 1; t <= k; t++){
            cf += coef[t];
            cs += cons[t];
            best = max(best, cf * bs[t] + cs);
        }
    }

    cout << B - best << '\n';

    return 0;
}