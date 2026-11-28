deque<ll> q;

// 最小值
for (ll i = 1; i <= n; i++) {
    while (!q.empty() && a[q.back()] >= a[i]) q.pop_back();
    q.push_back(i);
    if (i >= k) {
        while (!q.empty() && q.front() <= i - k) q.pop_front();
        cout << a[q.front()] << ' ';
    }
}
cout << endl;
q.clear();

// 最大值
for (ll i = 1; i <= n; i++) {
    while (!q.empty() && a[q.back()] <= a[i]) q.pop_back();
    q.push_back(i);
    if (i >= k) {
        while (!q.empty() && q.front() <= i - k) q.pop_front();
        cout << a[q.front()] << ' ';
    }
}
cout << endl;
