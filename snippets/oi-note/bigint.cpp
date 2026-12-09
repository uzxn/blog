constexpr ll MAXW = 8;
constexpr ll E8 = 1e8;

struct bigi {
    ll sign = 1;  // 符号位, 1 表示非负, -1 表示负
    ll size = 1, data[10005];

    // 访问数据
    ll& operator[](size_t i) {
        return data[i];
    }
    const ll& operator[](size_t i) const {
        return data[i];
    }

    // 构造函数
    bigi(void) {
        sign = 1, size = 1;
        memset(data, 0, sizeof(data));
    }
    bigi(ll x) {
        sign = 1;
        if (x < 0) sign = -1, x = -x;
        memset(data, 0, sizeof(data));
        size = 0;
        while (x > 0) {
            size++;
            data[size] = x % E8;
            x /= E8;
        }
        if (size == 0) size = 1;
    }
    bigi(string s) {
        sign = 1;
        if (!s.empty() && s.front() == '-') sign = -1, s = s.substr(1);
        while (!s.empty() && s.front() == '0') s = s.substr(1);  // 跳过前导零
        reverse(s.begin(), s.end());
        size = 1;
        memset(data, 0, sizeof(data));
        for (size_t i = 0, p10 = 1; i < s.size(); i++) {
            if (i > 0 && i % 8 == 0) size++, p10 = 1;
            data[size] += p10 * (s[i] - '0');
            p10 *= 10;
        }
    }

    // 转为字符串
    string str(void) const {
        ostringstream oss;
        if (sign < 0) oss << '-';
        oss << data[size] << setfill('0');
        for (ll i = size - 1; i > 0; i--) oss << setw(MAXW) << data[i];
        return oss.str();
    }

    // 重载运算符
    friend bool operator>(const bigi& a, const bigi& b) {
        if (a.sign != b.sign) return a.sign > b.sign;  // 不同号
        if (a.size != b.size) {                        // 同号, 不同位数
            if (a.sign > 0) return a.size > b.size;    // 都是正数
            return a.size < b.size;                    // 都是负数
        }
        for (ll i = a.size; i > 0; i--) {  // 同号, 同位数
            if (a[i] != b[i]) {            // 一旦有不同的位, 就结束比较
                if (a.sign > 0) return a[i] > b[i];  // 都是正数
                return a[i] < b[i];                  // 都是负数
            }
        }
        return false;  // 二者完全相同
    }
    friend bool operator<(const bigi& a, const bigi& b) {
        return b > a;
    }
    friend bool operator>=(const bigi& a, const bigi& b) {
        return !(a < b);
    }
    friend bool operator<=(const bigi& a, const bigi& b) {
        return !(a > b);
    }
    friend bool operator==(const bigi& a, const bigi& b) {
        if (a.sign != b.sign || a.size != b.size) return false;
        for (ll i = 1; i <= a.size; i++) {  // 同号且相同位数才进行比较
            if (a[i] != b[i]) return false;
        }
        return true;
    }
    friend bool operator!=(const bigi& a, const bigi& b) {
        return !(a == b);
    }
    friend bigi operator-(const bigi& a) {
        if (a.size == 1 && a[1] == 0) return a;  // a == 0
        bigi na = a;
        na.sign *= -1;
        return na;
    }
    friend bigi operator+(const bigi& a, const bigi& b) {
        if (a.sign > 0 && b.sign < 0) return a - (-b);        // a 正, b 负
        if (a.sign < 0 && b.sign > 0) return b - (-a);        // a 负, b 正
        if (a.sign < 0 && b.sign < 0) return -((-a) + (-b));  // 同负
        bigi c;                                               // 同正
        if (a < b) return b + a;                              // 保证 a >= b
        c.size = a.size;
        for (ll i = 1; i <= c.size; i++) c[i] = a[i] + b[i];
        for (ll i = 1; i <= c.size; i++) {
            if (c[i] >= E8) {
                if (i == c.size) c.size++;
                c[i + 1]++;
                c[i] -= E8;
            }
        }
        while (c.size > 1 && c[c.size] == 0) c.size--;
        return c;
    }
    friend bigi operator-(const bigi& a, const bigi& b) {
        if (a.sign > 0 && b.sign < 0) return a + (-b);     // a 正, b 负
        if (a.sign < 0 && b.sign > 0) return -((-a) + b);  // a 负, b 正
        if (a.sign < 0 && b.sign < 0) return (-b) - (-a);  // 同负
        bigi c;                                            // 同正
        if (a < b) return -(b - a);                        // 保证 a >= b
        c.size = a.size;
        for (ll i = 1; i <= c.size; i++) c[i] = a[i] - b[i];
        for (ll i = 1; i <= c.size; i++) {
            if (c[i] < 0) {
                c[i + 1]--;
                c[i] += E8;
            }
        }
        while (c.size > 1 && c[c.size] == 0) c.size--;
        return c;
    }
    friend bigi operator*(const bigi& a, const bigi& b) {
        if (a.sign > 0 && b.sign < 0) return -(a * (-b));  // a 正, b 负
        if (a.sign < 0 && b.sign > 0) return -((-a) * b);  // a 负, b 正
        if (a.sign < 0 && b.sign < 0) return (-a) * (-b);  // 同负
        bigi c;                                            // 同正
        if (a < b) return b * a;                           // 保证 a >= b
        c.size = a.size + b.size;
        for (ll i = 1; i <= b.size; i++) {
            for (ll j = 1; j <= a.size; j++) {
                c[i + j - 1] += b[i] * a[j];
            }
        }
        for (ll i = 1; i <= c.size; i++) {
            if (c[i] >= E8) {
                if (i == c.size) c.size++;
                c[i + 1] += c[i] / E8;
                c[i] %= E8;
            }
        }
        while (c.size > 1 && c[c.size] == 0) c.size--;
        return c;
    }
    friend bigi qpow(bigi a, ll b) {
        bigi r = 1;
        for (; b; b >>= 1) {
            if (b & 1) r = r * a;
            a = a * a;
        }
        return r;
    }
};
