ll n, a[100005], b[100005];

cin >> n;
for (ll i = 1; i <= n; i++) cin >> a[i];

copy(a + 1, a + 1 + n, b + 1);
sort(b + 1, b + 1 + n);

ll k = unique(b + 1, b + 1 + n) - b - 1;

for (ll i = 1; i <= n; i++) {
    cout << lower_bound(b + 1, b + k + 1, a[i]) - b << ' ';
}

/*
set<ll> s;
unordered_map<ll, ll> id2v, v2id;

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
*/
