#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ALL(v) (v).begin(), (v).end()
#define BIT(mask, i) (((mask) >> (i)) & 1)
#define MASK(i) (1LL << (i))
#define FAST_IO ios::sync_with_stdio(0); cin.tie(0);
#define FILE_IO freopen(task".INP","r",stdin); freopen(task".OUT","w",stdout);
#define task ""

int n;

struct Node{
    Node* child[26];
    Node(){
        for(int i = 0; i < 26; i++) child[i] = NULL;
    }
    int cnt = 0, maxn = 0;
};

Node root;

void add(const string &s, Node* a, int id){
    if(id >= s.size()){
        ++a -> cnt;
        a -> maxn = max(a -> maxn, a -> cnt);
        return;
    }
    if(!(a -> child[s[id] - 'a'])){
        a -> child[s[id] - 'a'] = new Node();
    }
    add(s, a -> child[s[id] - 'a'], id + 1);
    a -> maxn = max(a -> maxn, a -> child[s[id] - 'a'] -> maxn);
}

int dfs(Node* a, const string &s, int id){
    if(a == NULL){
        return -1;
    }
    if(id == s.size()){
        return a -> maxn;
    }
    char c = s[id];
    return dfs(a -> child[c - 'a'], s, id + 1);
}

int main(){
    FAST_IO

    cin >> n;

    for(int i = 1; i <= n; i++){
        string s;
        cin >> s;
        add(s, &root, 0);
    }

    int q; cin >> q;
    while(q--){
        string s;
        cin >> s;

        cout << dfs(&root, s, 0) << '\n';
    }

    return 0;
}