
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP", "r", stdin); freopen(task".OUT", "w", stdout);
#define task ""

const int N = 1e5 + 5;

struct Photo {
    ll s;
    int id;

    bool operator<(const Photo& other) const {
        return s < other.s;
    }
};

int n, m;
Photo a[N];
int pos[N];
ll pref[N];

vector<int> bad_pos;
vector<ll> bad_pref;

ll get_valid_sum(int x) {
    if (x == 0) return 0;
    int cnt = upper_bound(ALL(bad_pos), x) - bad_pos.begin();
    return pref[x] - bad_pref[cnt];
}

int get_valid_count(int x) {
    if (x == 0) return 0;
    int cnt = upper_bound(ALL(bad_pos), x) - bad_pos.begin();
    return x - cnt;
}

int main() {
    FAST_IO

    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        cin >> a[i].s;
        a[i].id = i;
    }

    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; i++) {
        pos[a[i].id] = i;
        pref[i] = pref[i - 1] + a[i].s;
    }

    string trace_ans(n, '0');
    vector<ll> t_ans(m + 1, 0);
    for (int k = 1; k <= m; k++) {
        ll cap1, cap2;
        int len_L;
        cin >> cap1 >> cap2 >> len_L;

        bool swapped = false;

        if (cap1 > cap2) {
            swap(cap1, cap2);
            swapped = true;
        }

        bad_pos.assign(len_L, 0);

        for (int i = 0; i < len_L; i++) {
            int original_id;
            cin >> original_id;
            bad_pos[i] = pos[original_id];
        }

        sort(ALL(bad_pos));
        bad_pref.assign(len_L + 1, 0);
        for (int i = 0; i < len_L; i++) {
            bad_pref[i + 1] = bad_pref[i] + a[bad_pos[i]].s;
        }

        int l = 1, r = n, p1 = 0;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (get_valid_sum(mid) <= cap1) {
                p1 = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }

        ll used_cap1 = get_valid_sum(p1);
        l = p1 + 1;
        r = n;
        int p2 = p1;

        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (get_valid_sum(mid) - used_cap1 <= cap2) {
                p2 = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }

        t_ans[k] = get_valid_count(p2);

        if (k == 1) {
            char disk1 = swapped ? '2' : '1';
            char disk2 = swapped ? '1' : '2';
            vector<bool> is_bad(n + 1, false);
            for (int p : bad_pos) {
                is_bad[p] = true;
            }
            for (int i = 1; i <= p1; i++) {
                if (!is_bad[i]) {
                    trace_ans[a[i].id - 1] = disk1;
                }
            }
            for (int i = p1 + 1; i <= p2; i++) {
                if (!is_bad[i]) {
                    trace_ans[a[i].id - 1] = disk2;
                }
            }
        }
    }

    cout << t_ans[1] << "\n";
    cout << trace_ans << "\n";
    for (int k = 2; k <= m; k++) {
        cout << t_ans[k] << " ";
    }
    cout << "\n";

    return 0;
}
