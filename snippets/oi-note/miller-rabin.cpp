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
