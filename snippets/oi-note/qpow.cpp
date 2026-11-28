ll qpow(ll a, ll b, ll p) {
    ll r = 1;
    for (; b; b >>= 1) {
        if (b & 1) r = r * a % p;
        a = a * a % p;
    }
    return r;
}
