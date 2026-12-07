constexpr ll N = 1e5 + 5, M = 2e5 + 5;

struct Edge {
    ll v, nxt;
} edge[M];

ll cnt;
void add(ll f, ll t) {
    cnt++;
    edge[cnt] = {t, head[f]};
    head[f] = cnt;
}

ll color[N];
bool dfs(ll u, ll c) {
    color[u] = c;
    for (ll i = head[u]; i; i = edge[i].nxt) {
        ll v = edge[i].v;
        if (!color[v]) {                     // 如果 color 为空 (没有染色)
            if (dfs(v, 3 - c)) return true;  // 有奇环
        } else {
            if (color[v] == c) return true;  // 有奇环
        }
    }
    return false;
}

int main(void) {
    cin >> n >> m;
    for (ll i = 1; i <= m; i++) {
        ll a, b;
        cin >> a >> b;
        add(a, b);
        add(b, a);
    }
    bool flag = false;
    for (ll i = 1; i <= n; i++) {
        if (!color[i]) {
            if (dfs(u, 1)) {
                flag = true;
                break;
            }
        }
    }
    if (flag)
        cout << "NO";
    else
        cout << "YES";
    return 0;
}
