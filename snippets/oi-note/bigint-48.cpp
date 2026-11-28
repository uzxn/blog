constexpr ll E16 = 1e16;

struct ull {
    ll h, m, l;
    friend ull operator+(ull a, ll b) {
        a.m += (b + a.l) / E16;
        a.l = (b + a.l) % E16;
        return a;
    }
    friend ull operator+(ull a, ull b) {
        a.m += (b.l + a.l) / E16;
        a.l = (b.l + a.l) % E16;
        a.h += (b.m + a.m) / E16;
        a.m = (b.m + a.m) % E16;
        a.h = (b.h + a.h) % E16;
        return a;
    }
};

ull read(void) {
    string s;
    cin >> s;
    ll h = 0, m = 0, l = 0, n = s.size(), i = 0;
    if (n > 32 && n <= 48)
        while (i < n - 32) h = h * 10 + s[i++] - '0';
    if (n > 16 && n <= 48)
        while (i < n - 16) m = m * 10 + s[i++] - '0';
    if (n > 0 && n <= 48)
        while (i < n) l = l * 10 + s[i++] - '0';
    ull a = {h, m, l};
    return a;
}

void write(ull a) {
    if (a.h > 0)
        printf("%lld%016lld%016lld", a.h, a.m, a.l);
    else if (a.m > 0)
        printf("%lld%016lld", a.m, a.l);
    else if (a.l > 0)
        printf("%lld", a.l);
}
