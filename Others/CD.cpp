#include<bits/stdc++.h>
#define ll long long
using namespace std;

const int MAXN = 2e5 + 5;
int n, k;
ll a[MAXN], t[2 * MAXN];

ll query(int l, int r){
    ll res = LLONG_MIN;
    for(l += n, r += n + 1; l < r; l >>= 1, r >>= 1){
        if(l & 1) res = max(res, t[l++]);
        if(r & 1) res = max(res, t[--r]);
    }
    return res;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    freopen("CD.INP", "r", stdin);
    freopen("CD.OUT", "w", stdout);

    cin >> n >> k;

    for(int i = 0; i < n; i++) cin >> a[i];

    for(int i = 0; i < n; i++) t[n + i] = a[i];
    for(int i = n - 1; i >= 1; i--) t[i] = max(t[2 * i], t[2 * i + 1]);

    vector<int> L(n), R(n);
    stack<int> st;
    for(int i = 0; i < n; i++){
        while(!st.empty() && a[st.top()] >= a[i]) st.pop();
        L[i] = st.empty() ? 0 : st.top() + 1;
        st.push(i);
    }
    while(!st.empty()) st.pop();
    for(int i = n - 1; i >= 0; i--){
        while(!st.empty() && a[st.top()] >= a[i]) st.pop();
        R[i] = st.empty() ? n - 1 : st.top() - 1;
        st.push(i);
    }

    ll best = LLONG_MIN;
    int bestL = 0, bestR = 0, bestlen = 0;
    for(int i = 0; i < n; i++){
        int l = L[i], r = R[i];
        int len = r - l + 1;
        if(len < k) continue;
        ll val = a[i] + query(l, r);
        if(val > best || (val == best && len > bestlen)){
            best = val;
            bestL = l;
            bestR = r;
            bestlen = len;
        }
    }

    cout << best << ' ' << bestL << ' ' << bestR << '\n';

    return 0;
}