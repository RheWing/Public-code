#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);

const int MAXN = 105;
int X, Y, K, M;
int dist[MAXN][MAXN];
queue<pair<int, int>> q;

int main() {
    FAST_IO

    cin >> X >> Y >> K >> M;

    memset(dist, -1, sizeof(dist));

    dist[0][0] = 0;
    q.push({0, 0});

    int res = M;

    while (!q.empty()) {
        int a = q.front().first;
        int b = q.front().second;
        q.pop();

        res = min(res, abs(a + b - M));

        if (dist[a][b] == K) continue;

        int t;
        int na[6], nb[6];

        na[0] = X;
        nb[0] = b;

        na[1] = a;
        nb[1] = Y;

        na[2] = 0;
        nb[2] = b;

        na[3] = a;
        nb[3] = 0;

        t = min(a, Y - b);
        na[4] = a - t;
        nb[4] = b + t;

        t = min(b, X - a);
        na[5] = a + t;
        nb[5] = b - t;

        for (int i = 0; i < 6; i++) {
            if (dist[na[i]][nb[i]] != -1) continue;
            dist[na[i]][nb[i]] = dist[a][b] + 1;
            q.push({na[i], nb[i]});
        }
    }

    cout << res << '\n';

    return 0;
}