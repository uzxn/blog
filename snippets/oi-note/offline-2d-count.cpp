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
