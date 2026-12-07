constexpr ll N = 505, M = 50005;

ll n, m, e, ans;
ll head[N], cnt, match[N];

bool vis[N];

struct Edge {
    ll v, nxt;
} edge[M];

void add(ll f, ll t) {
    cnt++;
    edge[cnt] = {t, head[f]};
    head[f] = cnt;
}

bool dfs(ll u) {
    for (ll i = head[u]; i; i = edge[i].nxt) {
        ll v = edge[i].v;
        if (vis[v]) continue;
        vis[v] = 1;
        if (!match[v] || dfs(match[v])) {
            match[v] = u;
            return true;
        }
    }
    return false;
}

int main(void) {
    cin >> n >> m >> e;
    for (ll i = 1; i <= e; i++) {
        ll u, v;
        cin >> u >> v;
        add(u, v);
    }
    for (ll i = 1; i <= n; i++) {
        memset(vis, 0, sizeof(vis));
        if (dfs(i)) ans++;
    }
    cout << ans;
    return 0;
}
