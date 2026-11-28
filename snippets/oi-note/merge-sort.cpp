void merge_sort(ll* a, ll begin, ll end) {
    if (begin >= end) return;

    ll mid = begin + (end - begin) / 2;

    merge_sort(a, begin, mid);
    merge_sort(a, mid + 1, end);

    ll i = begin;
    ll left = begin, right = mid + 1;

    while (left <= mid && right <= end) {
        if (a[left] <= a[right]) {
            helper[i++] = a[left++];
        } else {
            helper[i++] = a[right++];
        }
    }

    while (left <= mid) helper[i++] = a[left++];
    while (right <= end) helper[i++] = a[right++];

    memcpy(a + begin, helper + begin, sizeof(ll) * (end - begin + 1));
}
