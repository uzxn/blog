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
