ll read(void) {
    ll n = 0;
    bool f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar()) c == '-' && (f = 0);
    for (; isdigit(c); c = getchar()) n = (n << 1) + (n << 3) + (c ^ 48);
    return f ? n : ~n + 1;
}
