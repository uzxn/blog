---
date: 2026-10-12
slug: oi-note
authors:
  - uzxn
tags:
  - C++
  - 算法
---

# OI 笔记

<!-- more -->

## 基础算法

### 整数域二分

开区间二分写法：

![image](./binary_search.png)

STL 函数（适用于 **升序** 数组或 vector）：

```cpp
bool binary_search(It first, It last, const T& value);  // 判断 value 是否存在
It lower_bound(It first, It last, const T& value);  // 返回第一个 >= value 的位置
It upper_bound(It first, It last, const T& value);  // 返回第一个 > value 的位置
```

vector 传参使用 `.begin()` 和 `.end()`。

`upper_bound - lower_bound` 即为 value 的个数。

返回值是 **迭代器或地址**，减去 `.begin()` 或数组首地址才能得到下标。

### 实数域二分

使用常规的 `while (l + eps < r)` 可能会造成死循环，此时可采取如下的写法

```cpp
for (int i = 1; i <= 1000; i++) {
    mid = (l + r) / 2.0;
    check(mid) ? l = mid : r = mid;
}
```

手动设定二分次数，不会出现死循环，最终答案区间长度缩小到原来的 $2^{-1000}$。

### 数列离散化

#### 重复元素相同 ID（一一映射）

先复制一份数组，用 `sort()` 排序，再用 `unique()` 去重，查找时用 `lower_bound()` 求下标。

`unique()` 的返回值是 **去重后最后一个元素的下一个元素** 的地址（开区间）。

- 如果下标从 1 开始，`unique(b + 1, b + 1 + n)` 去重后开头有 k 个元素，则返回 `b[k + 1]` 的地址，求 k 则减 **`b + 1`**
- 如果下标从 0 开始，`unique(b, b + n)` 去重后开头有 k 个元素，则返回 `b[k]` 的地址，求 k 则减 **`b`**

或者使用 set，两个数组 `id2v`、`v2id` 分别表示从 **离散化的 ID 到原值** 和从 **原值到离散化的 ID** 的映射。

**set 写法较慢。**

```cpp
ll n, a[100005], b[100005];

cin >> n;
for (ll i = 1; i <= n; i++) cin >> a[i];

copy(a + 1, a + 1 + n, b + 1);
sort(b + 1, b + 1 + n);

ll k = unique(b + 1, b + 1 + n) - b - 1;

for (ll i = 1; i <= n; i++) {
    cout << lower_bound(b + 1, b + k + 1, a[i]) - b << ' ';
}

/*
set<ll> s;
unordered_map<ll, ll> id2v, v2id;

for (ll i = 1; i <= n; i++) {
    cin >> a[i];
    s.insert(a[i]);
}

ll id_cnt = 0;
for (ll v : s) {
    id_cnt++;
    v2id[v] = id_cnt;
    id2v[id_cnt] = v;
}
*/
```

#### 重复元素不同 ID（离散化的 ID 是一个排列）

使用 pair，第一个数为原值，第二个数为下标，排序后取出下标即可。

## 数据结构

### 双栈模拟队列

使用两个栈 f 和 s 实现一个队列。push 时插入到 f 中；pop 时如果为 s 为空就把 f 中的元素依次插入 s，再让 s 栈顶元素出栈。

```cpp
struct Queue {
    vector<ll> f, s;
    void push(ll x) { f.push_back(x); }
    void pop(void) {
        if (s.empty()) {
            while (!f.empty()) {
                s.push_back(f.back());
                f.pop_back();
            }
        }
        s.pop_back();
    }
    ll front(void) {
        if (s.empty()) {
            while (!f.empty()) {
                s.push_back(f.back());
                f.pop_back();
            }
        }
        return s.back();
    }
    ll size(void) { return f.size() + s.size(); }
    bool empty(void) { return f.empty() && s.empty(); }
};
```

### 异或双向链表

实现双向链表时，在 Node 中加入 `Node *lr = left ^ right`，即前后两个节点地址的 **异或值**。

正向遍历时维护上一个节点地址 `left`，通过 `lr ^ left` 即可得到 `right`；反向遍历时维护上一个节点地址 `right`，通过 `lr ^ right` 即可得到 `left`。

### 堆 / 优先队列 / priority_queue

priority_queue 默认是 **大根堆**（堆顶为最大元素）。

**小根堆** 请使用 greater：`priority_queue<ll, vector<ll>, greater<ll>> q;`

或重新定义比较函数：

```cpp
struct compare {
    bool operator()(int a, int b) { return a > b; }  // 这里定义了小根堆
};
priority_queue<int, vector<int>, compare> q_min;
```

- `empty()`：检查队列是否为空。
- `size()`：返回队列中的元素数量。
- `top()`：返回队列顶部的元素（不删除它）。
- `push()`：向队列添加一个元素。
- `pop()`：移除队列顶部的元素。

### 单调栈 / 后出现的较大元素

使用 deque 便于理解，注意栈中存的是 **数组下标**。

```
deque:
    front ... ... back
```

求后出现的较大元素时，栈中从 `front` 到 `back` **单调递减**。队尾被淘汰的元素的答案就是新加入的元素。

```cpp
deque<ll> q;

for (ll i = 1; i <= n; i++) {
    while (!q.empty() && a[q.back()] < a[i]) {
        ans[q.back()] = i;
        q.pop_back();
    }
    q.push_back(i);
}

for (ll i = 1; i <= n; i++) cout << ans[i] << ' ';
cout << endl;
```

### 单调队列 / 滑动窗口 RMQ

使用 deque，注意队列中存的是 **数组下标**。

```
deque:
    front ... ... back
```

求最小值时，队列中从 `front` 到 `back` **单调递增**；求最大值时，队列中从 `front` 到 `back` **单调递减**。

先淘汰队尾元素，然后新元素入队，最后淘汰队首不在窗口内的元素。

```cpp
deque<ll> q;

// 最小值
for (ll i = 1; i <= n; i++) {
    while (!q.empty() && a[q.back()] >= a[i]) q.pop_back();
    q.push_back(i);
    if (i >= k) {
        while (!q.empty() && q.front() <= i - k) q.pop_front();
        cout << a[q.front()] << ' ';
    }
}
cout << endl;
q.clear();

// 最大值
for (ll i = 1; i <= n; i++) {
    while (!q.empty() && a[q.back()] <= a[i]) q.pop_back();
    q.push_back(i);
    if (i >= k) {
        while (!q.empty() && q.front() <= i - k) q.pop_front();
        cout << a[q.front()] << ' ';
    }
}
cout << endl;
```

### 并查集

初始化时把 `fa[i]` 设为 `i`，表示每个元素自身构成单元集合。

`tot` 表示当前的集合个数。每当 `merge()` 两个不同集合的元素时，`tot` 减一。当 `tot` 为 1 时，所有元素连通。

`getf()` 使用路径压缩。

`merge()` 注意先求 `fx` 和 `fy`，再把 `fx` 挂到 `fy` 的名下。

```cpp
struct DSU {
    ll n, tot;
    vector<ll> fa;

    DSU(ll param) {
        n = tot = param;
        fa.resize(n + 1);
        for (ll i = 1; i <= n; i++) fa[i] = i;
    }

    ll getf(ll x) {
        if (fa[x] == x) return x;
        return fa[x] = getf(fa[x]);
    }

    void merge(ll x, ll y) {
        ll fx = getf(x), fy = getf(y);
        if (fx == fy) return;
        fa[fx] = fy;
        tot--;
    }
};
```

### 树状数组

数组起始下标必须是 1，否则对于下标 0，0 ± lowbit(0) 都是 0，会造成死循环。

`add()` 的循环条件是 `i <= n`，这里 `n` 是序列中数的个数。

`get()` 的循环条件是 `i > 0`，原因见上。

```cpp
ll lowbit(ll x) { return x & -x; }

struct BIT {
    ll n;
    vector<ll> data;

    BIT(ll param) {
        n = param;
        data.resize(n + 1, 0);
    }

    void add(ll i, ll x) {
        for (; i <= n; i += lowbit(i)) data[i] += x;
    }

    ll get(ll i) {
        ll sum = 0;
        for (; i > 0; i -= lowbit(i)) sum += data[i];
        return sum;
    }

    ll get(ll l, ll r) { return get(r) - get(l - 1); }
};
```

### 离线二维数点 / 静态区间不超过 k 的个数

给定数列 $\{a_n\}$，求区间 $[l,r]$ 中不超过 $k$ 的数有多少个，仅询问无修改。

对于所有询问，按照 $k$ 从小到大排序。从小到大地加入数列中的项，达到某个 $k$ 时就统计对应的 $[l,r]$ 中已经加入了多少个数。

加入数列中的某一项，就在该项的位置上加 1；统计已经加了多少个数，就是区间求和。使用树状数组。

```cpp
// 数列中的项的值与下标, 按值排序
struct A {
    ll val, idx;
    friend bool operator<(const A& a, const A& b) {
        if (a.val == b.val) return a.idx < b.idx;
        return a.val < b.val;
    }
} a[N];

// 询问, 按 k 排序
struct Q {
    ll l, r, k, idx;
    friend bool operator<(const Q& a, const Q& b) {
        if (a.k == b.k) return a.idx < b.idx;
        return a.k < b.k;
    }
} qr[N];

ll ans[N];

int main(void) {
    ll n, m;
    cin >> n >> m;

    for (ll i = 1; i <= n; i++) {
        cin >> a[i].val;
        a[i].idx = i;
    }
    for (ll i = 1; i <= m; i++) {
        cin >> qr[i].l >> qr[i].r >> qr[i].k;
        qr[i].idx = i;
    }
    sort(a + 1, a + 1 + n);
    sort(qr + 1, qr + 1 + m);

    BIT tr(n);
    for (ll i = 1, j = 1; i <= m; i++) {
        while (j <= n && a[j].val <= qr[i].k) {
            tr.add(a[j].idx, 1);
            j++;
        }
        ans[qr[i].idx] = tr.get(qr[i].l, qr[i].r);
    }

    for (ll i = 1; i <= m; i++) cout << ans[i] << endl;
    return 0;
}
```

### 静态区间第 k 小

整体二分。

[P1533 可怜的狗狗](https://www.luogu.com.cn/problem/P1533)

```cpp
#include <bits/stdc++.h>
#define endl '\n'
using namespace std;
using ll = long long;

constexpr ll N = 3e5 + 5;

struct Query {
    ll l, r, k, idx;
    friend bool operator<(const Query a, const Query b) {
        if (a.l == b.l) return a.r < b.r;
        return a.l < b.l;
    }
};

struct Node {
    ll v, idx;
    friend bool operator<(const Node a, const Node b) {
        if (a.v == b.v) return a.idx < b.idx;
        return a.v < b.v;
    }
};

struct BIT {
    ll n;
    vector<ll> data;
    BIT(ll param) {
        n = param;
        data.resize(n + 1, 0);
    }
    void add(ll i, ll x) {
        for (; i <= n; i += i & -i) data[i] += x;
    }
    ll get(ll i) {
        ll sum = 0;
        for (; i > 0; i -= i & -i) sum += data[i];
        return sum;
    }
    ll get(ll l, ll r) { return get(r) - get(l - 1); }
};

#define search(a, b, c, d)         \
    do {                           \
        ll _l = a, _r = b;         \
        while (_l + 1 < _r) {      \
            ll _m = (_l + _r) / 2; \
            c ? _l = _m : _r = _m; \
        }                          \
        d;                         \
    } while (0)

ll n, m, ans[N];
Node a[N];
Query q[N];

void solve(BIT& bit, ll valL, ll valR, Query* query, ll queryL, ll queryR) {
    if (queryL > queryR) return;
    if (valL == valR) {
        for (ll i = queryL; i <= queryR; i++) ans[query[i].idx] = valL;
        return;
    }

    ll valM = (valL + valR) / 2;
    ll front = 0, back = 0;
    search(0, n + 1, a[_m].v < valL, front = _r);
    search(0, n + 1, a[_m].v <= valM, back = _l);
    for (ll i = front; i <= back; i++) bit.add(a[i].idx, 1);

    ll p1 = queryL - 1;
    for (ll i = queryL; i <= queryR; i++) {
        const ll cnt = bit.get(query[i].l, query[i].r);
        if (query[i].k <= cnt) {
            swap(query[i], query[p1 + 1]);
            p1++;
        } else {
            query[i].k -= cnt;
        }
    }

    for (ll i = front; i <= back; i++) bit.add(a[i].idx, -1);
    solve(bit, valL, valM, query, queryL, p1);
    solve(bit, valM + 1, valR, query, p1 + 1, queryR);
}

int main(void) {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
#endif

    cin >> n >> m;
    for (ll i = 1; i <= n; i++) {
        cin >> a[i].v;
        a[i].idx = i;
    }
    for (ll i = 1; i <= m; i++) {
        cin >> q[i].l >> q[i].r >> q[i].k;
        q[i].idx = i;
    }
    sort(a + 1, a + 1 + n);
    sort(q + 1, q + 1 + m);

    BIT bit(n);
    solve(bit, a[1].v, a[n].v, q, 1, m);
    for (ll i = 1; i <= m; i++) cout << ans[i] << endl;

    return 0;
}
```

### ST 表

`data[k][i]` 表示以 $a_i$ 为左端点、长度为 $2^k$ 的一段区间信息，右端点是 $a_{i+2^k-1}$。其中 $k\ge 0$，$i\ge 1$。

把较小的一维放在前面，遍历时应按 **先第一维，再第二维** 的顺序访问，即：

```cpp
for (int k = 0; k <= K; k++)
    for (int i = 1; i + (1 << k) - 1 <= n; i++)
        ...
```

这样在 C/C++ 行优先存储下，内层 `i` 连续访问，缓存友好。

第一维大小应为 $\lfloor\log_2 n\rfloor+1$，下标范围是 $0\sim\lfloor\log_2 n\rfloor$。例如序列总长度 $n=10^5$，则第一维大小应为 $\bold{17}$，最大可访问下标是 `data[16][...]`，因为 $2^{16}=65536$ 大于序列总长度的一半，所以查询整个序列时，用两个长度为 $2^{16}$ 的区间即可覆盖整个序列。

```cpp
constexpr ll N = 1e5 + 5;
constexpr ll LOGN = 18;

struct ST {
    ll n;
    ll st[LOGN][N], lg[N];

    // 构建 ST 表
    void build(ll* a, ll param) {
        n = param;
        lg[1] = 0;
        for (ll i = 2; i <= n; i++) lg[i] = lg[i >> 1] + 1;
        for (ll i = 1; i <= n; i++) st[0][i] = a[i];
        for (ll k = 1; k <= lg[n]; k++) {
            for (ll i = 1; i + (1 << k) - 1 <= n; i++) {
                st[k][i] = max(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    // 查询区间 [l, r] 的最大值
    ll query(ll l, ll r) {
        ll k = lg[r - l + 1];
        return max(st[k][l], st[k][r - (1 << k) + 1]);
    }
};
```

### Trie / 字典树 / 前缀树

`insert()` 的实现有两种：第一种是仅在末尾节点 `val++`，用于统计单个字符串的出现次数；第二种是途中所有节点 `val++`，此时可以方便的查询某个前缀出现的次数。

此处的实现为 **第二种**。

```cpp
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
```

## 排序

### 归并排序

`begin > end` 表示空区间（无效区间）。`begin == end` 时无需排序。

注意 while 的条件是 `&&`。

空间复杂度 $O(n)$。

```cpp
void merge_sort(ll* a, ll begin, ll end) {
    if (begin >= end) return;

    ll mid = begin + (end - begin) / 2;

    merge_sort(a, begin, mid);
    merge_sort(a, mid + 1, end);

    ll i = begin;
    ll left = begin, right = mid + 1;

    while (left <= mid && right <= end) {
        if (a[left] <= a[right]) {
            helper[i++] = a[left++];
        } else {
            helper[i++] = a[right++];
        }
    }

    while (left <= mid) helper[i++] = a[left++];
    while (right <= end) helper[i++] = a[right++];

    memcpy(a + begin, helper + begin, sizeof(ll) * (end - begin + 1));
}
```

### 归并排序求逆序对

```cpp
void merge_sort(ll* a, ll begin, ll end) {
    if (begin >= end) return;
 
    ll mid = begin + (end - begin) / 2;
 
    merge_sort(a, begin, mid);
    merge_sort(a, mid + 1, end);
 
    ll i = begin;
    ll left = begin, right = mid + 1;

    while (left <= mid && right <= end) {
        if (a[left] <= a[right]) {
            helper[i++] = a[left++];
        } else {
            ans += mid - left + 1;  // 左半段剩余元素都与 a[right] 构成逆序对
            helper[i++] = a[right++];
        }
    }

    while (left <= mid) helper[i++] = a[left++];  // 不再计数
    while (right <= end) helper[i++] = a[right++];
 
    memcpy(a + begin, helper + begin, sizeof(ll) * (end - begin + 1));
}
```

### 快速排序

`begin > end` 表示空区间（无效区间）。`begin == end` 时无需排序。

随机选择基准元素 `pivot`，通过一次遍历将原数组分为三个区：**小于** `pivot` 的，**等于** `pivot` 的，**大于** `pivot` 的，然后在小于和大于的区间内递归执行。

此处采用非常规写法。在遍历过程中，`[begin, p1]` 表示 **小于** `pivot` 的区间，`[p1 + 1, p2]` 表示 **等于** `pivot` 的区间，`[p2 + 1, i - 1]` 表示 **大于** `pivot` 的区间。

初始时三个区间都为空，应将 `p1`、`p2` 均设为 `begin - 1`。

空间复杂度 $O(1)$。

```cpp
void quick_sort(ll* a, ll begin, ll end) {
    if (begin >= end) return;

    ll pivot = a[range_rand(begin, end)];
    ll p1 = begin - 1, p2 = begin - 1;

    for (ll i = begin; i <= end; i++) {
        if (a[i] < pivot) {
            swap(a + i, a + p2 + 1);
            swap(a + p2 + 1, a + p1 + 1);
            p1++, p2++;
        } else if (a[i] == pivot) {
            swap(a + i, a + p2 + 1);
            p2++;
        }
    }

    quick_sort(a, begin, p1);
    quick_sort(a, p2 + 1, end);
}
```

### 基数排序

低位优先（LSD），先按照低 16 位排序，再按照高 16 位排序。

取低 16 位：`x & 0xffffll`；取高 16 位：`x >> 16 & 0xffffll`。

**涉及移位操作的整数字面量建议带上 `ll` 或 `ull` 后缀。**

内部排序采用计数排序，用 `cnt` 数组记录出现的次数，累加前缀和。写入时从后往前，次数前缀和先自减，然后作为写入的数组下标。

只能用于非负整数的排序，且元素的最大值不超过 $2^{32}-1$。

空间复杂度 $O(n+V)$，$V$ 为 16 位的值域大小。

```cpp
void radix_sort(ll* a, ll begin, ll end) {
    for (ll i = begin; i <= end; i++) cnt[a[i] & 0xffffll]++;
    for (ll i = 1; i <= 0xffffll; i++) cnt[i] += cnt[i - 1];

    // 低 16 位排序的结果写入 b 数组
    for (ll i = end; i >= begin; i--) {
        cnt[a[i] & 0xffffll]--;
        b[begin + cnt[a[i] & 0xffffll]] = a[i];
    }

    memset(cnt, 0, sizeof(cnt));

    for (ll i = begin; i <= end; i++) cnt[b[i] >> 16 & 0xffffll]++;
    for (ll i = 1; i <= 0xffffll; i++) cnt[i] += cnt[i - 1];

    // b 数组按高 16 位排序后再写入原数组
    for (ll i = end; i >= begin; i--) {
        cnt[b[i] >> 16 & 0xffffll]--;
        a[begin + cnt[b[i] >> 16 & 0xffffll]] = b[i];
    }
}
```

### 滚动锦标赛排序

仅供娱乐。

```cpp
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
```

## 数学

### GCD 与 LCM

$\gcd(a,b)\times\mathrm{lcm}(a,b)=ab$。

C++17 标准库函数，自带取绝对值（返回值为非负整数）：

```cpp
#include <numeric>
template<class M, class N>
constexpr std::common_type_t<M, N> gcd(M m, N n);
constexpr std::common_type_t<M, N> lcm(M m, N n);
```

手写版本，注意 `lcm()` 应先除后乘，防止溢出：

```cpp
ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }
ll lcm(ll a, ll b) { return a / gcd(a, b) * b; }
```

对于多个数：$\gcd(a,b,c)=\gcd(\gcd(a,b),c)$，$\mathrm{lcm}(a,b,c)=\mathrm{lcm}(\mathrm{lcm}(a,b),c)$。

$\gcd(ab,ac,bc)\times\mathrm{lcm}(a,b,c)=abc$，$\frac{(a,b,c)^2}{(a,b)(a,c)(b,c)} = \frac{[a,b,c]^2}{[a,b][a,c][b,c]}$。

### 费马小定理与欧拉定理

$\varphi(n)$ 表示 $[1,n]$ 的正整数中与 $n$ 互质的个数。特别地，当 $p$ 为素数时，$\varphi(p) = p-1$。

欧拉定理：当 $\gcd(a,m)=1$ 时，有 $a^{\varphi(m)}\equiv 1\pmod m$。

当 $m$ 为素数且 $\gcd(a,m)=1$ 时，有 $\varphi(m)=m-1$，此时欧拉定理即为费马小定理：$a^{m-1}\equiv 1\pmod m$。等价地，当 $m$ 为素数时，对任意整数 $a$，有 $a^m\equiv a\pmod m$。

扩展欧拉定理：设 $\varphi=\varphi(m)$，$b$ 为非负整数，则

- 当 $\gcd(a,m)=1$ 时，有 $a^b\equiv a^{b\bmod \varphi}\pmod m$

- 当 $\gcd(a,m)\ne 1$ 且 $b<\varphi$ 时，直接使用快速幂计算 $a^b\bmod m$

- 当 $\gcd(a,m)\ne 1$ 且 $b\ge \varphi$ 时，有 $a^b\equiv a^{\varphi+(b\bmod \varphi)}\pmod m$

```cpp
ll qpow(ll a, ll b, ll p) {
    ll r = 1 % p;  // p == 1 时为 0
    for (; b; b >>= 1) {
        if (b & 1) r = r * a % p;
        a = a * a % p;
    }
    return r;
}
```

### 取模和逆元

当 $p$ 为素数时，若 $b$ 不是 $p$ 的倍数，则有 $b^{-1} \equiv b^{p-2} \pmod p$。

```cpp
(a + b) % mod = ((a % mod) + (b % mod)) % mod
(a - b) % mod = ((a % mod) + mod - (b % mod)) % mod
(a * b) % mod = ((a % mod) * (b % mod)) % mod
(a / b) % mod = ((a % mod) * (inv(b) % mod)) % mod
```

用递推方法求前 $n$ 个正整数的逆元，以下等式均为模 $p$ 意义：

1. 对于正整数 $x$，做带余除法：设 $p=kx+r$ $(r<x)$，其中 $k=\lfloor\frac{p}{x}\rfloor$，$r=p\bmod x$，显然有 $p>k$，则 $kx+r = 0$
2. 反解 $x$，得 $x = -rk^{-1}$
3. 两边取倒数，得 $x^{-1} = -kr^{-1}$

注意 $-k$ 为负数，不能直接乘，用 $p-k$ 替换 $k$，得到 $x$ 的逆元：$(p-k)r^{-1}$，其中 $k=\lfloor\frac{p}{x}\rfloor$，$r=p\bmod x$。

因为 $r<x$，所以在从小到大递推 $x^{-1}$ 的时候，可以直接使用 $r^{-1}$。补一个 $1^{-1} = 1$。

用前缀积求任意 $n$ 个正整数的逆元：设 $T_i$ 为前缀积，从后往前，$T_i^{-1}=a_{i+1}T_{i+1}^{-1}$，则 $a_i^{-1}=T_{i-1}T_i^{-1}$。

### 因数枚举

枚举因数 $d$，遍历 $d$ 的倍数 $x$。

时间复杂度为调和级数 $O(\frac{N}{1}+\frac{N}{2}+\frac{N}{3}+...+\frac{N}{N}) \approx O(N\log N)$。

```cpp
for (ll d = 1; d <= N; d++) {
    for (ll x = d; x <= N; x += d) {
        res[x].push_back(d);
    }
}
```

### 素因数分解与欧拉函数

```cpp
vector<ll> breakdown(ll n) {
    vector<ll> res;
    for (ll i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            while (n % i == 0) n /= i;
            res.push_back(i);
        }
    }
    if (n != 1) res.push_back(n);
    return res;
}
```

根据素因数分解，欧拉函数 $\varphi(n) = n\times\frac{p_1-1}{p_1}\times\frac{p_2-1}{p_2}\times...\times\frac{p_k-1}{p_k}$，其中 $p_1,p_2,...,p_k$ 为 $n$ 分解出来的不同素因子。

```cpp
ll phi(ll n) {
    ll ans = n;
    for (ll i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            ans = ans / i * (i - 1);
            while (n % i == 0) n /= i;
        }
    }
    if (n != 1) ans = ans / n * (n - 1);
    return ans;
}
```

### 筛法

素数筛，可同时求最小素因子、欧拉函数和莫比乌斯函数。

使用 `bitset` / `vector<bool>` 的埃氏筛比线性筛更快。

`long long` 数组长度大于 $10^7$ 会炸空间。欧拉函数和莫比乌斯函数一般现用现求，不用全筛出来。

$\varphi(x)$ 是积性函数：若 $\gcd(a,b)=1$，则 $\varphi(ab) = \varphi(a)\varphi(b)$。特别地，当 $k$ 为奇数时，$\varphi(2k)=\varphi(k)$。

```cpp
struct Sieve {
    vector<bool> is_prime;
    vector<ll> primes;
    // vector<ll> min_prime_fact;
    // vector<ll> phi, mu;

    Sieve(ll n) {
        is_prime.resize(n + 1, 1);
        is_prime[0] = is_prime[1] = 0;

        primes.clear();
        // min_prime_fact.resize(n + 1);
        // phi.resize(n + 1);
        // phi[1] = 1;
        // mu.resize(n + 1);
        // mu[1] = 1;

        for (ll i = 2; i * i <= n; i++) {
            if (is_prime[i]) {
                for (ll j = i * i; j <= n; j += i) {
                    is_prime[j] = 0;
                    // if (min_prime_fact[j] == 0) {
                    //     min_prime_fact[j] = i;
                    // }
                }
            }
        }

        for (ll i = 2; i <= n; i++) {
            if (is_prime[i]) {
                primes.push_back(i);
                // min_prime_fact[i] = i;
                // phi[i] = i - 1;
                // mu[i] = -1;
            } else {
                // const ll k = i / min_prime_fact[i];
                // if (k % min_prime_fact[i] == 0) {
                //     phi[i] = phi[k] * min_prime_fact[i];
                //     mu[i] = 0;
                // } else {
                //     phi[i] = phi[k] * (min_prime_fact[i] - 1);
                //     mu[i] = -mu[k];
                // }
            }
        }
    }
};
```

### Lucas 定理

$\mathrm{C}_n^m = \binom{n}{m}$。当 $n<m$ 时，规定 $\binom{n}{m}=0$。

当 $p$ 为素数时，$\binom{n}{m} \equiv \binom{n\bmod p}{m\bmod p} \times \binom{\lfloor n/p \rfloor}{\lfloor m/p \rfloor} \pmod p$，其中第一项使用常规方法（杨辉三角递推预处理 $p\times p$）计算，第二项继续使用 Lucas 定理。

```cpp
ll binom(ll n, ll m) {
    if (n < m) return 0;
    return fac[n] * inv(fac[m]) % p * inv(fac[n - m]) % p;
}
ll lucas(ll n, ll m) {
    if (n == 0) return 1;
    return binom(n % p, m % p) * lucas(n / p, m / p) % p;
}
```

### Miller-Rabin 素性测试

```cpp
bool is_prime(ll n) {
    if (n == 0 || n == 1) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;  // 除了 2 的偶数

    ll u = n - 1, t = 0;
    while (n % 2 == 0) n >>= 1, t++;

    ll primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};  // 前 12 个素数

    for (ll prime : primes) {
        ll v = qpow(prime, u, n);
        if (v == 0 || v == 1 || v == n - 1) continue;
        for (ll i = 1; i <= t; i++) {
            v = v * v % n;
            if (v == 1) return false;
            if (v == n - 1 && i < t) {
                v = 1;
                break;
            }
        }
        if (v != 1) return false;
    }

    return true;
}
```

### 矩阵

```cpp
struct mat {
    ll row = 0, col = 0, data[105][105]{};

    // 数据访问
    ll* operator[](ll i) {
        return data[i];
    }
    const ll* operator[](ll i) const {
        return data[i];
    }

    // 构造函数
    mat(void) {}
    mat(ll param) : row(param), col(param) {}
    mat(ll param1, ll param2) : row(param1), col(param2) {}

    // 转为字符串
    string str(void) const {
        ostringstream oss;
        for (ll i = 1; i <= row; i++) {
            for (ll j = 1; j <= col; j++) {
                oss << data[i][j];
                if (j != col) oss << ' ';
            }
            if (i != row) oss << '\n';
        }
        return oss.str();
    }

    // 返回一个 n * n 的单位矩阵 (主对角线全为 1)
    static mat identity(ll n) {
        mat a(n);
        for (ll i = 1; i <= n; i++) a[i][i] = 1;
        return a;
    }

    // 运算
    friend mat operator+(mat a, mat b) {
        for (ll i = 1; i <= a.row; i++) {
            for (ll j = 1; j <= a.col; j++) a[i][j] += b[i][j];
        }
        return a;
    }
    friend mat operator*(mat a, mat b) {
        mat c(a.row, b.col);
        for (ll i = 1; i <= a.row; i++) {
            for (ll k = 1; k <= a.col; k++) {
                if (a.data[i][k] == 0) continue;
                for (ll j = 1; j <= b.col; j++)
                    c.data[i][j] += a.data[i][k] * b.data[k][j];
            }
        }
        return c;
    }
    static mat qpow(mat a, ll b) {
        mat r = identity(a.row);
        for (; b; b >>= 1) {
            if (b & 1) r = r * a;
            a = a * a;
        }
        return r;
    }
    mat transpose(void) {  // 转置
        mat b(col, row);
        for (ll i = 1; i <= row; i++) {
            for (ll j = 1; j <= col; j++) b[j][i] = data[i][j];
        }
        return b;
    }
};
```

### 快速斐波那契

$O(\log_2 n)$，常数略小于矩阵乘法。

```cpp
unordered_map<ll, ll> ff;
ll f(ll x) {
    if (x == 1 || x == 2) return 1;
    if (ff[x]) return ff[x];
    ll t = x >> 1, a, b;
    if (x & 1) {
        a = f(t), b = f(t + 1);
        return ff[x] = a * a + b * b;
    } else {
        a = f(t), b = f(t - 1);
        return ff[x] = ((b << 1) + a) * a;
    }
}
```

### 空间解析几何

由于浮点数误差，用 $\cos \theta = \frac{\vec{a} \cdot \vec{b}}{|\vec{a}| |\vec{b}|}$ 算向量夹角时可能会出现 **超出** $[-1,1]$ 的数，后续计算 $\sin \theta$ 时会导致 **负数开根** 出现 `NaN`。

求面积用叉乘。

```cpp
// 点坐标或向量坐标
struct Point {
    double x = 0.0, y = 0.0, z = 0.0;
    friend Point operator+(Point a, Point b) {  // 向量加法
        a.x += b.x, a.y += b.y, a.z += b.z;
        return a;
    }
    friend Point operator-(Point a, Point b) {  // 向量减法
        a.x -= b.x, a.y -= b.y, a.z -= b.z;
        return a;
    }
    friend Point operator*(double t, Point a) {  // 数乘向量
        a.x *= t, a.y *= t, a.z *= t;
        return a;
    }
    friend double operator*(Point a, Point b) {  // 数量积 (点乘, 内积)
        double s = a.x * b.x + a.y * b.y + a.z * b.z;
        return s;
    }
    double length(void) { return sqrt(*this * *this); }  // 点到原点距离 / 向量长度
};

// 向量积 (叉乘, 外积): 其长度为以 a, b 为邻边的平行四边形面积
Point cross(Point a, Point b) {
    Point c;
    c.x = a.y * b.z - a.z * b.y;
    c.y = a.z * b.x - a.x * b.z;
    c.z = a.x * b.y - a.y * b.x;
    return c;
}

// 以 a, b 为邻边的三角形面积
double triangle(Point a, Point b) {
    if (a.length() == 0 || b.length() == 0) return 0;
    return 0.5 * cross(a, b).length();
}

// 求直线与平面交点
// 直线 (参数方程): x = x0 + t dx; y = y0 + t dy; z = z0 + t dz
// 平面: A x + B y + C z + D = 0;
// (A x0 + B y0 + C z0 + D) + t (A dx + B dy + C dz) = 0
// t = -(A x0 + B y0 + C z0 + D) / (A dx + B dy + C dz)
Point intersect(Point p, Point d, double A, double B, double C, double D) {
    double u = A * p.x + B * p.y + C * p.z + D;
    double v = A * d.x + B * d.y + C * d.z;
    return p - u / v * d;
}
```

## 字符串

### 字符串双模哈希

[P11276 第一首歌](https://www.luogu.com.cn/problem/P11276)

- 第一组：Base $137$，Mod $10^9+7$
- 第二组：Base $139$，Mod $10^9+9$

```cpp
struct Hash {
    ll base, mod, p[N], hs[N];

    Hash(ll b, ll n, ll m) {
        base = b, mod = m, p[0] = 1;
        for (ll i = 1; i <= n; i++) {
            p[i] = p[i - 1] * base % mod;
        }
    }

    void make(string s) {
        ll n = s.size();
        s = '0' + s, hs[0] = 0;
        for (ll i = 1; i <= n; i++) {
            hs[i] = (hs[i - 1] * base % mod + s[i]) % mod;
        }
    }

    ll get(ll l, ll r) {
        ll len = r - l + 1;
        return (hs[r] + mod - hs[l - 1] * p[len] % mod) % mod;
    }
} hs1(137, 1e6, 1e9 + 7), hs2(139, 1e6, 1e9 + 9);
```

## 图论

### 最小生成树 / MST

采用 Kruskal 算法：将所有边按照边权排序，依次连边，当节点全连通时即为最小生成树。

注意连边时要判断两个节点是否在同一个集合中。

```cpp
// 连接 x 和 y 的边, 按照边权 z 排序
struct A {
    ll x, y, z;
    friend bool operator<(const A& a, const A& b) { return a.z < b.z; }
} a[N];

int main(void) {
    cin >> n >> m;
    for (ll i = 1; i <= m; i++) {
        cin >> a[i].x >> a[i].y >> a[i].z;
    }
    sort(a + 1, a + 1 + m);

    DSU dsu(n);
    ll ans = 0;  // 最小生成树的边权和
    for (ll i = 1; i <= m; i++) {
        if (dsu.tot == 1) break;  // 已经全连通
        if (dsu.getf(a[i].x) != dsu.getf(a[i].y)) {
            dsu.merge(a[i].x, a[i].y);
            ans += a[i].z;
        }
    }

    if (dsu.tot == 1) {
        cout << ans << endl;
    } else {
        cout << "NO\n";  // 所有边都连上仍然不连通
    }
    return 0;
}
```

### 单源最短路径 / Dijkstra

使用 priority_queue，其中 `top` 为最小距离。

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

constexpr ll INF = 1e15;
constexpr ll N = 1e5 + 5, M = 5e5 + 5;

struct Edge {
    ll t, val, nxt;
} e[M];

ll h[N], idx;
void add_edge(ll f, ll t, ll v) {
    idx++;
    e[idx] = {t, v, h[f]};
    h[f] = idx;
}

struct node {
    ll pos, dis;
    node(ll p, ll d) { pos = p, dis = d; }
    friend bool operator<(const node& a, const node& b) { return a.dis > b.dis; }
};

bitset<N> vis;
ll n, m, s, dis[N];

void dij(ll start) {
    vis.reset();
    for (ll i = 1; i <= n; i++) dis[i] = INF;
    dis[start] = 0;

    priority_queue<node> q;
    q.push(node(start, 0));

    while (!q.empty()) {
        node t = q.top();
        q.pop();

        if (vis[t.pos]) continue;
        vis[t.pos] = 1;

        for (ll i = h[t.pos]; i; i = e[i].nxt) {
            ll v = e[i].t;
            if (dis[v] > dis[t.pos] + e[i].val) {
                dis[v] = dis[t.pos] + e[i].val;
                q.push(node(v, dis[v]));
            }
        }
    }
}

int main(void) {
    cin >> n >> m >> s;
    while (m--) {
        ll u, v, w;
        cin >> u >> v >> w;
        add_edge(u, v, w);
    }

    dij(s);

    for (ll i = 1; i <= n; i++) {
        if (dis[i] == INF)
            cout << "INF ";
        else
            cout << dis[i] << ' ';
    }
    cout << endl;
    return 0;
}
```

### 拓扑排序 / 先后顺序约束

$x \rightarrow y$ 表示 $x$ **先于** $y$ 被输出。

入度为 0 的点必然在开头。

统计每个点的入度，入度为 0 就加入队列。

当队列不为空则循环：输出队首元素，删除队首元素，遍历队首元素能走到的节点并入度 −1（删除队首元素的所有连边），如果入度为 0 就入队。

```cpp
queue<ll> q;

for (ll i = 1; i <= n; i++) {
    ll x, y;
    cin >> x >> y;
    in[y]++;
}

for (ll i = 1; i <= n; i++) {
    if (in[i] == 0) q.push(i);
}

while (!q.empty()) {
    ll x = q.front();
    q.pop();
    cout << x << ' ';
    for (ll i : g[x]) {
        in[i]--;
        if (in[i] == 0) q.push(i);
    }
}
```

### 最近公共祖先 / LCA

```cpp
constexpr ll N = 5e5 + 5;

struct Edge {
    ll f, t, nxt;
} edge[N * 2];

ll cnt, head[N];
void add_edge(ll f, ll t) {
    cnt++;
    edge[cnt] = {f, t, head[f]};
    head[f] = cnt;
}

ll fa[N];
ll getf(ll x) {
    if (x == fa[x]) return x;
    return fa[x] = getf(fa[x]);
}

struct query {
    ll node, id;
    query(ll n, ll i) { node = n, id = i; }
};

ll n, m, s, ans[N];
vector<query> q[N];

bool vis[N];
void tarjan(ll u) {
    vis[u] = true;
    for (ll i = head[u]; i; i = edge[i].nxt) {
        ll v = edge[i].t;
        if (!vis[v]) {
            tarjan(v);
            fa[v] = u;
        }
    }
    for (auto i : q[u]) {
        ll node = i.node, id = i.id;
        if (vis[node]) ans[id] = getf(node);
    }
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> s;
    for (ll i = 1; i <= n; i++) fa[i] = i;
    for (ll i = 1; i < n; i++) {
        ll x, y;
        cin >> x >> y;
        add_edge(x, y);
        add_edge(y, x);
    }
    for (ll i = 1; i <= m; i++) {
        ll a, b;
        cin >> a >> b;
        q[a].push_back(query(b, i));
        q[b].push_back(query(a, i));
    }
    tarjan(s);
    for (ll i = 1; i <= m; i++) cout << ans[i] << endl;
    return 0;
}
```

### 欧拉路径

- 欧拉回路：通过图中每条边恰好一次的回路。
- 欧拉通路：通过图中每条边恰好一次的通路。
- 欧拉图：具有欧拉回路的图。
- 半欧拉图：具有欧拉通路但不具有欧拉回路的图。

无向图是欧拉图当且仅当：非零度顶点是连通的；顶点的度数都是偶数。

无向图是半欧拉图当且仅当：非零度顶点是连通的；恰有 2 个奇度顶点。

有向图是欧拉图当且仅当：非零度顶点是强连通的；每个顶点的入度和出度相等。

有向图是半欧拉图当且仅当：非零度顶点是弱连通的；恰有一个顶点的出度与入度之差为 1；恰有一个顶点的入度与出度之差为 1；其他顶点的入度和出度相等。

```cpp
void dfs(ll u) {
    for (ll& i = h[u]; i; i = e[i].nxt) {
        if (e[i].v) {
            e[i].v = 0;
            dfs(e[i].t);
        }
        if (!i) break;
    }
    st[++tp] = u;
}
```

### 判断二分图

```cpp
constexpr ll N = 1e5 + 5, M = 2e5 + 5;

struct Edge {
    ll v, nxt;
} edge[M];

ll cnt;
void add(ll f, ll t) {
    cnt++;
    edge[cnt] = {t, head[f]};
    head[f] = cnt;
}

ll color[N];
bool dfs(ll u, ll c) {
    color[u] = c;
    for (ll i = head[u]; i; i = edge[i].nxt) {
        ll v = edge[i].v;
        if (!color[v]) {                     // 如果 color 为空 (没有染色)
            if (dfs(v, 3 - c)) return true;  // 有奇环
        } else {
            if (color[v] == c) return true;  // 有奇环
        }
    }
    return false;
}

int main(void) {
    cin >> n >> m;
    for (ll i = 1; i <= m; i++) {
        ll a, b;
        cin >> a >> b;
        add(a, b);
        add(b, a);
    }
    bool flag = false;
    for (ll i = 1; i <= n; i++) {
        if (!color[i]) {
            if (dfs(u, 1)) {
                flag = true;
                break;
            }
        }
    }
    if (flag)
        cout << "NO";
    else
        cout << "YES";
    return 0;
}
```

### 二分图最大匹配

```cpp
constexpr ll N = 505, M = 50005;

ll n, m, e, ans;
ll head[N], cnt, match[N];

bool vis[N];

struct Edge {
    ll v, nxt;
} edge[M];

void add(ll f, ll t) {
    cnt++;
    edge[cnt] = {t, head[f]};
    head[f] = cnt;
}

bool dfs(ll u) {
    for (ll i = head[u]; i; i = edge[i].nxt) {
        ll v = edge[i].v;
        if (vis[v]) continue;
        vis[v] = 1;
        if (!match[v] || dfs(match[v])) {
            match[v] = u;
            return true;
        }
    }
    return false;
}

int main(void) {
    cin >> n >> m >> e;
    for (ll i = 1; i <= e; i++) {
        ll u, v;
        cin >> u >> v;
        add(u, v);
    }
    for (ll i = 1; i <= n; i++) {
        memset(vis, 0, sizeof(vis));
        if (dfs(i)) ans++;
    }
    cout << ans;
    return 0;
}
```

## 其他

### 快速读入

```cpp
ll read(void) {
    ll n = 0;
    bool f = 1;
    char c = getchar();
    while (!isdigit(c)) {
        c == '-' && (f = 0);
        c = getchar();
    }
    while (isdigit(c)) {
        n = (n << 1) + (n << 3) + (c ^ 48);
        c = getchar();
    }
    return f ? n : ~n + 1;
}
```

```cpp
ll read(void) {
    ll n = 0;
    bool f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar()) c == '-' && (f = 0);
    for (; isdigit(c); c = getchar()) n = (n << 1) + (n << 3) + (c ^ 48);
    return f ? n : ~n + 1;
}
```

### 高精度整数

```cpp
constexpr ll MAXW = 8;
constexpr ll E8 = 1e8;

struct bigi {
    ll sign = 1;  // 符号位, 1 表示非负, -1 表示负
    ll size = 1, data[10005];

    // 数据访问
    ll& operator[](size_t i) {
        return data[i];
    }
    const ll& operator[](size_t i) const {
        return data[i];
    }

    // 构造函数
    bigi(void) {
        sign = 1, size = 1;
        memset(data, 0, sizeof(data));
    }
    bigi(ll x) {
        sign = 1;
        if (x < 0) sign = -1, x = -x;
        memset(data, 0, sizeof(data));
        size = 0;
        while (x > 0) {
            size++;
            data[size] = x % E8;
            x /= E8;
        }
        if (size == 0) size = 1;
    }
    bigi(string s) {
        sign = 1;
        if (!s.empty() && s.front() == '-') sign = -1, s = s.substr(1);
        while (!s.empty() && s.front() == '0') s = s.substr(1);  // 跳过前导零
        reverse(s.begin(), s.end());
        size = 1;
        memset(data, 0, sizeof(data));
        for (size_t i = 0, p10 = 1; i < s.size(); i++) {
            if (i > 0 && i % 8 == 0) size++, p10 = 1;
            data[size] += p10 * (s[i] - '0');
            p10 *= 10;
        }
    }

    // 转为字符串
    string str(void) const {
        ostringstream oss;
        if (sign < 0) oss << '-';
        oss << data[size] << setfill('0');
        for (ll i = size - 1; i > 0; i--) oss << setw(MAXW) << data[i];
        return oss.str();
    }

    // 运算
    friend bool operator>(const bigi& a, const bigi& b) {
        if (a.sign != b.sign) return a.sign > b.sign;  // 不同号
        if (a.size != b.size) {                        // 同号, 不同位数
            if (a.sign > 0) return a.size > b.size;    // 都是正数
            return a.size < b.size;                    // 都是负数
        }
        for (ll i = a.size; i > 0; i--) {  // 同号, 同位数
            if (a[i] != b[i]) {            // 一旦有不同的位, 就结束比较
                if (a.sign > 0) return a[i] > b[i];  // 都是正数
                return a[i] < b[i];                  // 都是负数
            }
        }
        return false;  // 二者完全相同
    }
    friend bool operator<(const bigi& a, const bigi& b) {
        return b > a;
    }
    friend bool operator>=(const bigi& a, const bigi& b) {
        return !(a < b);
    }
    friend bool operator<=(const bigi& a, const bigi& b) {
        return !(a > b);
    }
    friend bool operator==(const bigi& a, const bigi& b) {
        if (a.sign != b.sign || a.size != b.size) return false;
        for (ll i = 1; i <= a.size; i++) {  // 同号且相同位数才进行比较
            if (a[i] != b[i]) return false;
        }
        return true;
    }
    friend bool operator!=(const bigi& a, const bigi& b) {
        return !(a == b);
    }
    friend bigi operator-(const bigi& a) {
        if (a.size == 1 && a[1] == 0) return a;  // a == 0
        bigi na = a;
        na.sign *= -1;
        return na;
    }
    friend bigi operator+(const bigi& a, const bigi& b) {
        if (a.sign > 0 && b.sign < 0) return a - (-b);        // a 正, b 负
        if (a.sign < 0 && b.sign > 0) return b - (-a);        // a 负, b 正
        if (a.sign < 0 && b.sign < 0) return -((-a) + (-b));  // 同负
        bigi c;                                               // 同正
        if (a < b) return b + a;                              // 保证 a >= b
        c.size = a.size;
        for (ll i = 1; i <= c.size; i++) c[i] = a[i] + b[i];
        for (ll i = 1; i <= c.size; i++) {
            if (c[i] >= E8) {
                if (i == c.size) c.size++;
                c[i + 1]++;
                c[i] -= E8;
            }
        }
        while (c.size > 1 && c[c.size] == 0) c.size--;
        return c;
    }
    friend bigi operator-(const bigi& a, const bigi& b) {
        if (a.sign > 0 && b.sign < 0) return a + (-b);     // a 正, b 负
        if (a.sign < 0 && b.sign > 0) return -((-a) + b);  // a 负, b 正
        if (a.sign < 0 && b.sign < 0) return (-b) - (-a);  // 同负
        bigi c;                                            // 同正
        if (a < b) return -(b - a);                        // 保证 a >= b
        c.size = a.size;
        for (ll i = 1; i <= c.size; i++) c[i] = a[i] - b[i];
        for (ll i = 1; i <= c.size; i++) {
            if (c[i] < 0) {
                c[i + 1]--;
                c[i] += E8;
            }
        }
        while (c.size > 1 && c[c.size] == 0) c.size--;
        return c;
    }
    friend bigi operator*(const bigi& a, const bigi& b) {
        if (a.sign > 0 && b.sign < 0) return -(a * (-b));  // a 正, b 负
        if (a.sign < 0 && b.sign > 0) return -((-a) * b);  // a 负, b 正
        if (a.sign < 0 && b.sign < 0) return (-a) * (-b);  // 同负
        bigi c;                                            // 同正
        if (a < b) return b * a;                           // 保证 a >= b
        c.size = a.size + b.size;
        for (ll i = 1; i <= b.size; i++) {
            for (ll j = 1; j <= a.size; j++) {
                c[i + j - 1] += b[i] * a[j];
            }
        }
        for (ll i = 1; i <= c.size; i++) {
            if (c[i] >= E8) {
                if (i == c.size) c.size++;
                c[i + 1] += c[i] / E8;
                c[i] %= E8;
            }
        }
        while (c.size > 1 && c[c.size] == 0) c.size--;
        return c;
    }
    friend bigi qpow(bigi a, ll b) {
        bigi r = 1;
        for (; b; b >>= 1) {
            if (b & 1) r = r * a;
            a = a * a;
        }
        return r;
    }
};
```

### 生成随机数

生成 $[n,m]$ 内的随机整数。

```cpp
random_device rd;
mt19937 gen(rd());

ll range_random(ll n, ll m) {  // 闭区间 [n, m]
    uniform_int_distribution<ll> dist(n, m);
    return dist(gen);
}
```

### 连续正整数前缀异或

$O(1)$ 计算 $1 \oplus 2 \oplus 3 \oplus ... \oplus n$。

可通过前缀和方法计算 $l \sim r$ 的连续正整数异或 $l \oplus ... \oplus r$。

```cpp
ll xor_n(ll n) {
    switch (n % 4) {
        case 0: return n;
        case 1: return 1;
        case 2: return n + 1;
        case 3: return 0;
    }
}
```

## 附录

### 取整函数

```cpp
double floor(double num);  // 向下取整
double  ceil(double num);  // 向上取整
double round(double num);  // 四舍五入
```

### 输出精度控制

- 当 `fixed` 未设定时，`setprecision()` 表示 **总有效数字**
- 当 `fixed` 已设定时，`setprecision()` 表示 **小数点后的位数**

`fixed` 或 `setprecision()` 一旦使用，后面所有输出均会生效。使用 `cout << defaultfloat;` 恢复默认格式。

```cpp
#include <iomanip>
double num = 3.141592653589793238462643383279;
cout << fixed << setprecision(2) << num;  // 输出结果为 3.14
```

### 基础类型取值范围

```cpp
         short min = -32768
         short max =  32767
unsigned short max =  65535

         int min = -2147483648
         int max =  2147483647 (2e9)
unsigned int max =  4294967295 (4e9)

         long min = -9223372036854775808
         long max =  9223372036854775807 (9e18)
unsigned long max = 18446744073709551615 (1e19)

         long long min = -9223372036854775808
         long long max =  9223372036854775807 (9e18)
unsigned long long max = 18446744073709551615 (1e19)

  sizeof(char)    =  8
         char min = -128
         char max =  127
  signed char min = -128
  signed char max =  127
unsigned char max =  255
```

### GCC 编译选项

```
g++ -std=c++14 -O2 -pipe -Wall -Wextra -Wpedantic -Wshadow -Werror -fno-ms-extensions
```

- `-pipe`：编译链接加速
- `-Wshadow`：警告重名变量的作用域问题
- `-Werror`：把所有的 Warning 视为 Error
- `-fno-ms-extensions`：禁用微软 MSVC 扩展
- `-fexec-charset=gbk`：让生成的 .exe 使用 GBK 编码，可以在 Windows 中直接显示中文

### Clang 格式化选项

```
{ BasedOnStyle: Google,
IndentWidth: 4,
AllowShortBlocksOnASingleLine: Empty,
AllowShortFunctionsOnASingleLine: Empty,
ColumnLimit: 120 }
```

- `AllowShortBlocksOnASingleLine: Empty`：仅允许空代码块合并为单行
- `AllowShortFunctionsOnASingleLine: Empty`：仅允许空函数合并为单行
- `AlignConsecutiveMacros: AcrossEmptyLinesAndComments`：宏定义对齐

### AStyle 格式化选项

- 括号风格：Java
- 缩进风格：Spaces
- Tab 宽度：4

自定义选项：

```
-p -H -U
```

- 可简写为 `-pHU`
- `-p`：等价于 `--pad-oper`，运算符两侧加空格，包括逗号
- `-H`：等价于 `--pad-header`，if、for、while 等关键字后加空格
- `-U`：等价于 `--unpad-paren`，移除括号内外多余空格
