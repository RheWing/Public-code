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
};

Node root;

void add(string s){
    Node* a = &root;
    for(char c : s){
        if(!(a -> child[c - 'a'])) a -> child[c - 'a'] = new Node();
        a = a -> child[c - 'a'];
    }
}

int dfs(Node* a){
    int res = 1;
    for(int c = 0; c <= 25; c++){
        if(a -> child[c]) res += dfs(a -> child[c]);
    }
    return res;
}

int main(){
    FAST_IO

    cin >> n;

    for(int i = 1; i <= n; i++){
        string s;
        cin >> s;
        add(s);
    }

    cout << dfs(&root);

    return 0;
}