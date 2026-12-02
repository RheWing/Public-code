#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task ""

const int MAXN = 1e6 + 5;
int n;
int a[MAXN], d[MAXN], st[MAXN];

int main(){
    FAST_IO

    cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= n; i++) cin >> d[i];

    int top = 0;
    for(int i = 1; i <= n; i++){
        while(top > 0 && a[st[top - 1]] <= a[i]) top--;
        st[top++] = i;

        int L = max(1, i - d[i]);
        int pos = lower_bound(st, st + top, L) - st;
        cout << a[st[pos]] << ' ';
    }
    cout << '\n';

    return 0;
}