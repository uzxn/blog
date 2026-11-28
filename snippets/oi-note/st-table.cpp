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
    ll query(ll l, ll r) const {
        ll k = lg[r - l + 1];
        return max(st[k][l], st[k][r - (1 << k) + 1]);
    }
};
