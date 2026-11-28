ll read(void) {
    ll n = 0;
    bool f = 1;
    char c = getchar();
    while (!isdigit(c)) {
        c == '-' && (f = 0);
        c = getchar();
    }
    while (isdigit(c)) {
        n = (n << 1) + (n << 3) + (c ^ 48);
        c = getchar();
    }
    return f ? n : ~n + 1;
}
