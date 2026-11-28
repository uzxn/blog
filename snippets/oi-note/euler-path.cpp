void dfs(ll u) {
    for (ll& i = h[u]; i; i = e[i].nxt) {
        if (e[i].v) {
            e[i].v = 0;
            dfs(e[i].t);
        }
        if (!i) break;
    }
    st[++tp] = u;
}
