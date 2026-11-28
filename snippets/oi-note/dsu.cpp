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
