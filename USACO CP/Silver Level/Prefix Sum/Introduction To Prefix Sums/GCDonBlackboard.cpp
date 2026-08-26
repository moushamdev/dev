// Problem Link: https://atcoder.jp/contests/abc125/tasks/abc125_c

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> nums(N);
    vector<int> pref(N + 1); // pref[i] = gcd(nums[0], nums[1], ..., nums[i-1])
    vector<int> suff(N + 1); // suff[i] = gcd(nums[i], nums[i+1], ..., nums[N-1])
    for (int i = 0; i < N; i++)
    {
        cin >> nums[i];
        pref[i + 1] = gcd(pref[i], nums[i]);
    }
    for (int i = N-1; i >= 0; i--)
        suff[i] = gcd(suff[i+1], nums[i]);
        
    int res = 0;
    for (int i = 0; i < N; i++)
        res = max(res, gcd(pref[i], suff[i + 1]));

    cout << res;
    return 0;
}
