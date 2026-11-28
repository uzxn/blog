ll a[N];
set<ll> s;
unordered_map<ll, ll> v2id, id2v;

for (ll i = 1; i <= n; i++) {
    cin >> a[i];
    s.insert(a[i]);
}

ll id_cnt = 0;
for (ll v : s) {
    id_cnt++;
    v2id[v] = id_cnt;
    id2v[id_cnt] = v;
}
