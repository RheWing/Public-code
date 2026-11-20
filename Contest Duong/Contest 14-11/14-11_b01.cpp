#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task ""

const int MAXN = 2e5 + 5;
const int MAXA = 1000005;
int n;
int bit[MAXA], a[MAXN];
int dp_pref[MAXN], dp_suff[MAXN];

void update(int idx, int val) {
    for (; idx < MAXA; idx += idx & -idx) {
        bit[idx] = max(bit[idx], val);
    }
}

int query(int idx) {
    int res = 0;
    for (; idx > 0; idx -= idx & -idx) {
        res = max(res, bit[idx]);
    }
    return res;
}

int main() {
    FAST_IO

    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    int max_lis = 0;
    for (int i = 1; i <= n; ++i) {
        dp_pref[i] = query(a[i] - 1) + 1;
        update(a[i], dp_pref[i]);
        max_lis = max(max_lis, dp_pref[i]);
    }


    fill(bit, bit + MAXA, 0);    
    for (int i = n; i >= 1; --i) {
        int rev_val = MAXA - a[i];
        dp_suff[i] = query(rev_val - 1) + 1;
        update(rev_val, dp_suff[i]);
    }
    
    vector<int> cnt(max_lis + 1, 0);
    for (int i = 1; i <= n; ++i) {
        if (dp_pref[i] + dp_suff[i] - 1 == max_lis) {
            cnt[dp_pref[i]]++;
        }
    }

    int val = 0;
    for (int k = 1; k <= max_lis; ++k) {
        if (cnt[k] == 1) {
            val++;
        }
    }

    cout << n - val << "\n";

    return 0;
}
