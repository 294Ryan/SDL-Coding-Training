#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<long long> diff(n + 2, 0);

    for (int i = 0; i < m; i++) {
        int l, r;
        long long k;
        cin >> l >> r >> k;

        diff[l] += k;
        diff[r + 1] -= k;
    }

    vector<long long> need(n), a(n);

    long long sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += diff[i];
        need[i - 1] = sum;
    }

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    sort(need.begin(), need.end(), [](int a, int b){return a > b;} );
    sort(a.begin(), a.end());

    long long ans = 0;
    for (int i = 0; i < n; i++) {
        ans += need[i] * a[i];
    }

    cout << ans << '\n';

    return 0;
}