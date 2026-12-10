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

### 二分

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

### 浮点数二分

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
--8<-- "oi-note/discretize.cpp"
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
--8<-- "oi-note/priority-queue-compare.cpp"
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
--8<-- "oi-note/monotonic-stack.cpp"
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
--8<-- "oi-note/monotonic-queue.cpp"
```

### 并查集

初始化时把 `fa[i]` 设为 `i`，表示每个元素自身构成单元集合。

`tot` 表示当前的集合个数。每当 `merge()` 两个不同集合的元素时，`tot` 减一。当 `tot` 为 1 时，所有元素连通。

`getf()` 使用路径压缩。

`merge()` 注意先求 `fx` 和 `fy`，再把 `fx` 挂到 `fy` 的名下。

```cpp
--8<-- "oi-note/dsu.cpp"
```

### 树状数组

数组起始下标必须是 1，否则对于下标 0，0 ± lowbit(0) 都是 0，会造成死循环。

`add()` 的循环条件是 `i <= n`，这里 `n` 是序列中数的个数。

`get()` 的循环条件是 `i > 0`，原因见上。

```cpp
--8<-- "oi-note/fenwick.cpp"
```

### 离线二维数点 / 静态区间不超过 k 的个数

给定数列 $\{a_n\}$，求区间 $[l,r]$ 中不超过 $k$ 的数有多少个，仅询问无修改。

对于所有询问，按照 $k$ 从小到大排序。从小到大地加入数列中的项，达到某个 $k$ 时就统计对应的 $[l,r]$ 中已经加入了多少个数。

加入数列中的某一项，就在该项的位置上加 1；统计已经加了多少个数，就是区间求和。使用树状数组。

```cpp
--8<-- "oi-note/offline-2d-count.cpp"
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
--8<-- "oi-note/st-table.cpp"
```

### Trie / 字典树 / 前缀树

`insert()` 的实现有两种：第一种是仅在末尾节点 `val++`，用于统计单个字符串的出现次数；第二种是途中所有节点 `val++`，此时可以方便的查询某个前缀出现的次数。

此处的实现为 **第二种**。

```cpp
--8<-- "oi-note/trie.cpp"
```

## 排序

### 归并排序

`begin >= end` 表示空区间（无效区间）。

注意 while 的条件是 `&&`。

空间复杂度 $O(n)$。

```cpp
--8<-- "oi-note/merge-sort.cpp"
```

### 快速排序

`begin >= end` 表示空区间（无效区间）。

随机选择基准元素 `pivot`，通过一次遍历将原数组分为三个区：**小于** `pivot` 的，**等于** `pivot` 的，**大于** `pivot` 的，然后在小于和大于的区间内递归执行。

此处采用非常规写法。在遍历过程中，`[begin, p1]` 表示 **小于** `pivot` 的区间，`[p1 + 1, p2]` 表示 **等于** `pivot` 的区间，`[p2 + 1, i - 1]` 表示 **大于** `pivot` 的区间。

初始时三个区间都为空，应将 `p1`、`p2` 均设为 `begin - 1`。

空间复杂度 $O(1)$。

```cpp
--8<-- "oi-note/quick-sort.cpp"
```

### 基数排序

低位优先（LSD），先按照低 16 位排序，再按照高 16 位排序。

取低 16 位：`x & 0xffffll`；取高 16 位：`x >> 16 & 0xffffll`。

**涉及移位操作的整数字面量建议带上 `ll` 或 `ull` 后缀。**

内部排序采用计数排序，用 `cnt` 数组记录出现的次数，累加前缀和。写入时从后往前，次数前缀和先自减，然后作为写入的数组下标。

只能用于非负整数的排序，且元素的最大值不超过 $2^{32}-1$。

空间复杂度 $O(n+V)$，$V$ 为 16 位的值域大小。

```cpp
--8<-- "oi-note/radix-sort.cpp"
```

### 滚动锦标赛排序

仅供娱乐。

```cpp
--8<-- "oi-note/rolling-tournament-sort.cpp"
```

## 数学

### GCD 与 LCM

$\gcd(a,b)\times\mathrm{lcm}(a,b)=ab$。

```cpp
ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }
ll lcm(ll a, ll b) { return a * b / gcd(a, b); }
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
--8<-- "oi-note/qpow.cpp"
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

### 筛法

素数筛，求最小素因子、欧拉函数和莫比乌斯函数。

使用 `bitset` / `vector<bool>` 的埃氏筛比线性筛更快。

`long long` 数组长度大于 $10^7$ 会炸空间。欧拉函数和莫比乌斯函数一般现用现求，不用全筛出来。

$\varphi(x)$ 是积性函数：若 $\gcd(a,b)=1$，则 $\varphi(ab) = \varphi(a)\varphi(b)$。特别地，当 $k$ 为奇数时，$\varphi(2k)=\varphi(k)$。

根据素因子分解，$\varphi(n) = n\times\frac{p_1-1}{p_1}\times\frac{p_2-1}{p_2}\times\cdots\times\frac{p_k-1}{p_k}$，其中 $p_1,p_2,\cdots,p_k$ 为 $n$ 分解出来的不同素因子。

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
--8<-- "oi-note/miller-rabin.cpp"
```

### 矩阵

```cpp
--8<-- "oi-note/matrix.cpp"
```

### 快速斐波那契

$O(\log_2 n)$，常数略小于矩阵乘法。

```cpp
--8<-- "oi-note/fast-fibonacci.cpp"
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
--8<-- "oi-note/string-hash.cpp"
```

## 图论

### 最小生成树 / MST

采用 Kruskal 算法：将所有边按照边权排序，依次连边，当节点全连通时即为最小生成树。

注意连边时要判断两个节点是否在同一个集合中。

```cpp
--8<-- "oi-note/mst-kruskal.cpp"
```

### 单源最短路径 / Dijkstra

使用 priority_queue，其中 `top` 为最小距离。

```cpp
--8<-- "oi-note/dijkstra.cpp"
```

### 拓扑排序 / 先后顺序约束

$x \rightarrow y$ 表示 $x$ **先于** $y$ 被输出。

入度为 0 的点必然在开头。

统计每个点的入度，入度为 0 就加入队列。

当队列不为空则循环：输出队首元素，删除队首元素，遍历队首元素能走到的节点并入度 −1（删除队首元素的所有连边），如果入度为 0 就入队。

```cpp
--8<-- "oi-note/topological-sort.cpp"
```

### 最近公共祖先 / LCA

```cpp
--8<-- "oi-note/lca.cpp"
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
--8<-- "oi-note/euler-path.cpp"
```

### 判断二分图

```cpp
--8<-- "oi-note/bipartite-check.cpp"
```

### 二分图最大匹配

```cpp
--8<-- "oi-note/bipartite-matching.cpp"
```

## 其他

### 快速读入

```cpp
--8<-- "oi-note/fast-read-1.cpp"
```

```cpp
--8<-- "oi-note/fast-read-2.cpp"
```

### 高精度整数

```cpp
--8<-- "oi-note/bigint.cpp"
```

### 生成随机数

生成 $[n,m]$ 内的随机整数。

```cpp
--8<-- "oi-note/random.cpp"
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
g++ -std=c++14 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror -fno-ms-extensions
```

- `-Wshadow`：警告重名变量的作用域问题
- `-Werror`：把所有的 Warning 视为 Error
- `-fno-ms-extensions`：禁用微软 MSVC 扩展
- `-fexec-charset=gbk`：让生成的 .exe 使用 GBK 编码，可以在 Windows 中直接显示中文

### Clang 格式化选项

```
{ BasedOnStyle: Google,
IndentWidth: 4,
ColumnLimit: 120 }
```

- `AlignConsecutiveMacros: AcrossEmptyLinesAndComments`：对齐宏定义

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
