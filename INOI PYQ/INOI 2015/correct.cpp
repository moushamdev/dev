#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<long long> a(N), b(N);
    for (int i = 0; i < N; i++) cin >> a[i];
    for (int i = 0; i < N; i++) cin >> b[i];

    // Compute prefix sums of b
    vector<long long> pref(N+1, 0);
    for (int i = 0; i < N; i++) pref[i+1] = pref[i] + b[i];

    long long ans = LLONG_MIN;

    // Case 1: i == j
    for (int i = 0; i < N; i++) ans = max(ans, a[i]);

    // Prepare left[i] = a[i] - pref[i+1]  (start of segment)
    vector<long long> left(N);
    for (int i = 0; i < N; i++) left[i] = a[i] - pref[i+1];

    // Prepare right[i] = a[i] + pref[i]  (end of segment)
    vector<long long> right(N);
    for (int i = 0; i < N; i++) right[i] = a[i] + pref[i];

    // Non-wrap-around segments (i <= j)
    long long max_right = right[0];
    for (int i = 0; i < N; i++) {
        if (i > 0) max_right = max(max_right, right[i]);
        ans = max(ans, left[i] + max_right);
    }

    // Wrap-around segments (i > j)
    // Use suffix max of left[] and prefix max of right[]
    vector<long long> suffix_left(N), prefix_right(N);
    suffix_left[N-1] = left[N-1];
    for (int i = N-2; i >= 0; i--) suffix_left[i] = max(left[i], suffix_left[i+1]);

    prefix_right[0] = right[0];
    for (int i = 1; i < N; i++) prefix_right[i] = max(right[i], prefix_right[i-1]);

    for (int j = 0; j < N-1; j++) { // i > j
        ans = max(ans, suffix_left[j+1] + prefix_right[j]);
    }

    cout << ans << "\n";
    return 0;
}





































