queue<ll> q;

for (ll i = 1; i <= n; i++) {
    ll x, y;
    cin >> x >> y;
    in[y]++;
}

for (ll i = 1; i <= n; i++) {
    if (in[i] == 0) q.push(i);
}

while (!q.empty()) {
    ll x = q.front();
    q.pop();
    cout << x << ' ';
    for (ll i : g[x]) {
        in[i]--;
        if (in[i] == 0) q.push(i);
    }
}
