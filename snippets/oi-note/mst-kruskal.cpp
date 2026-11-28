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
