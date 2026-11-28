struct Trie {
    ll val = 0;
    unordered_map<char, Trie*> child;

    ~Trie() {
        for (auto c : child) delete c.second;
    }
};

void insert(Trie* root, string s) {
    Trie* cur = root;
    for (char c : s) {
        if (!cur->child.count(c)) cur->child[c] = new Trie;
        cur = cur->child[c];
        cur->val++;  // 途中所有节点 val++
    }
}

ll query(Trie* root, string s) {
    Trie* cur = root;
    for (char c : s) {
        if (!cur->child.count(c)) return 0;
        cur = cur->child[c];
    }
    return cur->val;
}
