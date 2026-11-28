struct N {
    ll v[999];
};

// 大于
bool operator>(const N& a, const N& b) {
    if (a.v[0] > b.v[0]) return 1;
    if (a.v[0] < b.v[0]) return 0;
    for (int i = a.v[0]; i > 0; i--) {
        if (a.v[i] > b.v[i]) return 1;
        if (a.v[i] < b.v[i]) return 0;
    }
    return 0;
}

// 小于
bool operator<(const N& a, const N& b) {
    if (a.v[0] > b.v[0]) return 0;
    if (a.v[0] < b.v[0]) return 1;
    for (int i = a.v[0]; i > 0; i--) {
        if (a.v[i] > b.v[i]) return 0;
        if (a.v[i] < b.v[i]) return 1;
    }
    return 0;
}

// 等于
bool operator==(const N& a, const N& b) {
    if (a.v[0] != b.v[0]) return 0;
    for (int i = 1; i <= a.v[0]; i++) {
        if (a.v[i] != b.v[i]) return 0;
    }
    return 1;
}

// 大于等于
bool operator>=(const N& a, const N& b) { return !(a < b); }

// 小于等于
bool operator<=(const N& a, const N& b) { return !(a > b); }

// 不等于
bool operator!=(const N& a, const N& b) { return !(a == b); }

// 高精加单精
N operator+(const N& a, ll b) {
    N r = a;
    r.v[1] += b;
    for (int i = 1; i <= r.v[0]; i++) {
        if (r.v[i] > 9999) {
            r.v[i + 1] += r.v[i] / 10000;
            r.v[i] %= 10000;
            if (i == r.v[0]) r.v[0]++;
        }
    }
    return r;
}

// 高精加高精
N operator+(const N& a, const N& b) {
    if (a.v[0] < b.v[0]) return b + a;
    N r = a;
    for (int i = 1; i <= b.v[0]; i++) r.v[i] += b.v[i];
    for (int i = 1; i <= r.v[0]; i++) {
        if (r.v[i] > 9999) {
            r.v[i + 1] += r.v[i] / 10000;
            r.v[i] %= 10000;
            if (i == r.v[0]) r.v[0]++;
        }
    }
    return r;
}

// 高精乘单精
N operator*(const N& a, ll b) {
    N r = a;
    for (int i = 1; i <= r.v[0]; i++) r.v[i] *= b;
    for (int i = 1; i <= r.v[0]; i++) {
        if (r.v[i] > 9999) {
            r.v[i + 1] += r.v[i] / 10000;
            r.v[i] %= 10000;
            if (i == r.v[0]) r.v[0]++;
        }
    }
    return r;
}

// 高精乘高精
N operator*(const N& a, const N& b) {
    if (a.v[0] < b.v[0]) return b * a;
    N r = {{1, 0}};
    for (int i = 1; i <= b.v[0]; i++) {
        for (int j = 1; j <= a.v[0]; j++) {
            r.v[i + j - 1] += a.v[j] * b.v[i];
        }
    }
    for (int i = 1; i <= r.v[0]; i++) {
        if (r.v[i] > 9999) {
            r.v[i + 1] += r.v[i] / 10000;
            r.v[i] %= 10000;
            if (i == r.v[0]) r.v[0]++;
        }
    }
    return r;
}

// 高精输入
N read(void) {
    N r = {{1, 0}};
    string s;
    cin >> s;
    while (s.size() % 4 != 0) s = "0" + s;
    r.v[0] = s.size() / 4;
    for (int i = s.size() - 1, cnt = 1; i > 0; i -= 4) {
        r.v[cnt] = s[i - 3] * 1000 + s[i - 2] * 100;
        r.v[cnt++] += s[i - 1] * 10 + s[i] - 53328;
    }
    return r;
}

// 高精输出
void write(N a) {
    printf("%lld", a.v[a.v[0]]);
    for (int i = a.v[0] - 1; i > 0; i--) {
        printf("%04lld", a.v[i]);
    }
    cout << endl;
}

// 字符串转高精
N str2N(string s) {
    N r = {{1, 0}};
    for (unsigned i = 0; i < s.size(); i++) {
        r = r * 10 + (s[i] - '0');
    }
    return r;
}
