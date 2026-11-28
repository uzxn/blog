#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

constexpr ll INF = 1e15;
constexpr ll N = 1e5 + 5, M = 5e5 + 5;

struct Edge {
    ll t, val, nxt;
} e[M];

ll h[N], idx;
void add_edge(ll f, ll t, ll v) {
    idx++;
    e[idx] = {t, v, h[f]};
    h[f] = idx;
}

struct node {
    ll pos, dis;
    node(ll p, ll d) { pos = p, dis = d; }
    friend bool operator<(const node& a, const node& b) { return a.dis > b.dis; }
};

bitset<N> vis;
ll n, m, s, dis[N];

void dij(ll start) {
    vis.reset();
    for (ll i = 1; i <= n; i++) dis[i] = INF;
    dis[start] = 0;

    priority_queue<node> q;
    q.push(node(start, 0));

    while (!q.empty()) {
        node t = q.top();
        q.pop();

        if (vis[t.pos]) continue;
        vis[t.pos] = 1;

        for (ll i = h[t.pos]; i; i = e[i].nxt) {
            ll v = e[i].t;
            if (dis[v] > dis[t.pos] + e[i].val) {
                dis[v] = dis[t.pos] + e[i].val;
                q.push(node(v, dis[v]));
            }
        }
    }
}

int main(void) {
    cin >> n >> m >> s;
    while (m--) {
        ll u, v, w;
        cin >> u >> v >> w;
        add_edge(u, v, w);
    }

    dij(s);

    for (ll i = 1; i <= n; i++) {
        if (dis[i] == INF)
            cout << "INF ";
        else
            cout << dis[i] << ' ';
    }
    cout << endl;
    return 0;
}
