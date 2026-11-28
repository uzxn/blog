void radix_sort(ll* a, ll begin, ll end) {
    for (ll i = begin; i <= end; i++) cnt[a[i] & 0xffffll]++;
    for (ll i = 1; i <= 0xffffll; i++) cnt[i] += cnt[i - 1];

    // 低 16 位排序的结果写入 b 数组
    for (ll i = end; i >= begin; i--) {
        cnt[a[i] & 0xffffll]--;
        b[begin + cnt[a[i] & 0xffffll]] = a[i];
    }

    memset(cnt, 0, sizeof(cnt));

    for (ll i = begin; i <= end; i++) cnt[b[i] >> 16 & 0xffffll]++;
    for (ll i = 1; i <= 0xffffll; i++) cnt[i] += cnt[i - 1];

    // b 数组按高 16 位排序后再写入原数组
    for (ll i = end; i >= begin; i--) {
        cnt[b[i] >> 16 & 0xffffll]--;
        a[begin + cnt[b[i] >> 16 & 0xffffll]] = b[i];
    }
}
