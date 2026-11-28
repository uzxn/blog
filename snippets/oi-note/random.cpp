random_device rd;
mt19937 gen(rd());

ll range_random(ll n, ll m) {  // 闭区间 [n, m]
    uniform_int_distribution<ll> dist(n, m);
    return dist(gen);
}
