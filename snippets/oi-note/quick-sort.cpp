void quick_sort(ll* a, ll begin, ll end) {
    if (begin >= end) return;

    ll pivot = a[range_rand(begin, end)];
    ll p1 = begin - 1, p2 = begin - 1;

    for (ll i = begin; i <= end; i++) {
        if (a[i] < pivot) {
            swap(a + i, a + p2 + 1);
            swap(a + p2 + 1, a + p1 + 1);
            p1++, p2++;
        } else if (a[i] == pivot) {
            swap(a + i, a + p2 + 1);
            p2++;
        }
    }

    quick_sort(a, begin, p1);
    quick_sort(a, p2 + 1, end);
}
