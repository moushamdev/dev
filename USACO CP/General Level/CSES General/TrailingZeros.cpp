// Problem Link: https://cses.fi/problemset/task/1618

#include <bits/stdc++.h>
using namespace std;

constexpr int five = 5;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    long long zeros = 0;
    while (n > 0)
    {
        n /= five;
        zeros += n;
    }

    cout << zeros;
    return 0;
}
