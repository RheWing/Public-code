#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task ""

const int MAXN = 1e5 + 5;
struct flower{
    int a, b;
};
int n, m;
flower c[MAXN];

int main(){
    FAST_IO

    cin >> n >> m;

    for(int i = 1; i <= m; i++){
        cin >> c[i].a >> c[i].b; 
    }

    
    return 0;
}