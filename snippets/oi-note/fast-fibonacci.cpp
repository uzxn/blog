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
