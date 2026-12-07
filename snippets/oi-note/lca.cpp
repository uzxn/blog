constexpr ll N = 5e5 + 5;

struct Edge {
    ll f, t, nxt;
} edge[N * 2];

ll cnt, head[N];
void add_edge(ll f, ll t) {
    cnt++;
    edge[cnt] = {f, t, head[f]};
    head[f] = cnt;
}

ll fa[N];
ll getf(ll x) {
    if (x == fa[x]) return x;
    return fa[x] = getf(fa[x]);
}

struct query {
    ll node, id;
    query(ll n, ll i) { node = n, id = i; }
};

ll n, m, s, ans[N];
vector<query> q[N];

bool vis[N];
void tarjan(ll u) {
    vis[u] = true;
    for (ll i = head[u]; i; i = edge[i].nxt) {
        ll v = edge[i].t;
        if (!vis[v]) {
            tarjan(v);
            fa[v] = u;
        }
    }
    for (auto i : q[u]) {
        ll node = i.node, id = i.id;
        if (vis[node]) ans[id] = getf(node);
    }
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> s;
    for (ll i = 1; i <= n; i++) fa[i] = i;
    for (ll i = 1; i < n; i++) {
        ll x, y;
        cin >> x >> y;
        add_edge(x, y);
        add_edge(y, x);
    }
    for (ll i = 1; i <= m; i++) {
        ll a, b;
        cin >> a >> b;
        q[a].push_back(query(b, i));
        q[b].push_back(query(a, i));
    }
    tarjan(s);
    for (ll i = 1; i <= m; i++) cout << ans[i] << endl;
    return 0;
}
