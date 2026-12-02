#include <bits/stdc++.h>
#include <random>

using namespace std;

int n, m;
int s[400005];

int main() {

    freopen("BAI2.INP", "r", stdin);
    freopen("BAI2.OUT", "w", stdout);

    random_device rd;
    mt19937 gen(rd());
    
    uniform_int_distribution<int> distrib(0, 1);

    cin >> n >> m;
    for(int i = 1; i < n; i++){
        int u, v;
        cin >> u >> v;
    }
    for(int i = 1; i <= m; i++) cin >> s[i];

    string ans;
    for(int i = 1; i <= n; i++){
        int random_bit = distrib(gen);
        ans += random_bit + '0';
    }
    cout << ans;

    return 0;
}