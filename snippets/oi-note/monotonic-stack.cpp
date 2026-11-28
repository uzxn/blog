deque<ll> q;

for (ll i = 1; i <= n; i++) {
    while (!q.empty() && a[q.back()] < a[i]) {
        ans[q.back()] = i;
        q.pop_back();
    }
    q.push_back(i);
}

for (ll i = 1; i <= n; i++) cout << ans[i] << ' ';
cout << endl;
