int winner(int a, int b, vector<int>& nums) {
    if (a == -1) return b;
    if (b == -1) return a;
    if (nums[a] < nums[b]) return a;
    return b;
}

void sort(vector<int>& nums) {
    vector<int> tree, ans;
    tree.reserve(nums.size() * 2 - 1);
    ans.reserve(nums.size());

    for (size_t i = 0; i < nums.size(); i++) {
        tree.push_back(i);
    }

    for (size_t i = 0; i < tree.size() - 1; i += 2) {
        tree.push_back(winner(tree[i], tree[i + 1], nums));
    }

    for (size_t i = 0; i < nums.size(); i++) {
        size_t root = tree.back();
        ans.push_back(nums[root]);
        tree[root] = -1;
        while (root < tree.size() - 1) {
            size_t parent = root / 2 + nums.size();
            tree[parent] = winner(tree[root], tree[root ^ 1], nums);
            root = parent;
        }
    }

    nums.assign(ans.begin(), ans.end());
}
