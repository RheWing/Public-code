#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task ""

const int MAXN = 200005;
int n;
ll a[MAXN];

bool isAP(const vector<ll>& v){
    if(v.size() <= 2) return true;
    ll d = v[1] - v[0];
    for(int i = 2; i < (int)v.size(); i++){
        if(v[i] - v[i - 1] != d) return false;
    }
    return true;
}

void print(const vector<ll>& A, const vector<ll>& B){
    cout << A.size() << " " << B.size() << "\n";
    for(ll x : A) cout << x << " ";
    cout << "\n";
    for(ll x : B) cout << x << " ";
    cout << "\n";
}

int main(){
    FAST_IO

    cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];
    sort(a + 1, a + n + 1);

    if(n == 2){
        print({a[1]}, {a[2]});
        return 0;
    }

    int pairs[3][2] = {{1, 2}, {1, 3}, {2, 3}};

    for(int t = 0; t < 3; t++){
        int x = pairs[t][0], y = pairs[t][1];
        ll s = a[x], d = a[y] - a[x];
        ll expected = s;

        vector<ll> A, B;
        for(int i = 1; i <= n; i++){
            if(a[i] == expected){
                A.push_back(a[i]);
                expected += d;
            }else{
                B.push_back(a[i]);
            }
        }

        if(B.empty()){
            B.push_back(A.back());
            A.pop_back();
        }
        if(isAP(B)){
            print(A, B);
            return 0;
        }
        if(A.size() >= 2){
            B.push_back(A.back());
            A.pop_back();
            sort(ALL(B));
            if(isAP(B)){
                print(A, B);
                return 0;
            }
        }
    }

    cout << -1 << "\n";
    return 0;
}