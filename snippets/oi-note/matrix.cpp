struct Mat {
    ll row, col, data[105][105];  // row 行 col 列
    Mat(ll param1, ll param2) {
        row = param1, col = param2;
        memset(data, sizeof(data));
    }
    ll* operator[](ll i) { return data[i]; }
};

Mat operator+(Mat a, Mat b) {
    for (ll i = 1; i <= a.row; i++) {
        for (ll j = 1; j <= a.col; j++) a[i][j] += b[i][j];
    }
    return a;
}

Mat operator*(Mat a, Mat b) {
    Mat c(a.row, b.col);
    for (ll i = 1; i <= a.row; i++) {
        for (ll j = 1; j <= b.col; j++) {
            c[i][j] = 0;
            for (ll k = 1; k <= a.col; k++) c[i][j] += a[i][k] * b[k][j];
        }
    }
    return c;
}

Mat qpow(Mat a, ll b) {
    Mat c(a.row, a.col);
    for (ll i = 1; i <= a.row; i++) c[i][i] = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = c * a;
        a = a * a;
    }
    return c;
}

void print(Mat a) {
    for (ll i = 1; i <= a.row; i++) {
        for (ll j = 1; j <= a.col; j++) cout << a[i][j] << ' ';
        cout << endl;
    }
}
