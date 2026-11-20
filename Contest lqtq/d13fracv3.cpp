#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const int MAXN = 5e5 + 5;
int h, k;
ll S[MAXN], Q[MAXN];

ll get(ll p, ll q){
    ll t = 1;
    while(p != 1 || q != 1){
        if(p > q){
            t = t * 2 + 1;
            p -= q;
        }
        else{
            t = t * 2;
            q -= p;
        }
    }
    return t;
}

int main(){
    FAST_IO

    cin >> h >> k;
    for(int i = 0; i < k; i++){
        ll p, q;
        cin >> p >> q;
        S[i] = get(p, q);
    }

    sort(S, S + k, greater<ll>());

    int top = 0;
    int head = 0, tail = 0, sz = 0;  
    ll cnt = 0;

    while(true){
        ll x = 0;
        if(top < k) x = S[top];
        if(sz > 0) x = max(x, Q[head]);
        while(top < k && S[top] == x) top++;
        while(sz > 0 && Q[head] == x){
            head = (head + 1) % MAXN;
            sz--;
        }
        if(top >= k && sz == 0) break; 
        Q[tail] = x / 2;
        tail = (tail + 1) % MAXN;
        sz++;
        cnt++;
    }

    cout << cnt;
    return 0;
}