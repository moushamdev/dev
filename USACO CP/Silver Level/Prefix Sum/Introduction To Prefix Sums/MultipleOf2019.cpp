// Problem Link: https://atcoder.jp/contests/abc164/tasks/abc164_d

#include <bits/stdc++.h>
using namespace std;

#define CONG_MOD 2019
#define BASE 10
int modulo[CONG_MOD]{1};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    cin >> S;

    long long prev = 0;
    long long ct = 0;
    int powered_base = 1; // 10^i = powered_base
    for (int i = S.size() - 1; i >= 0; i--, powered_base = (powered_base * 10) % CONG_MOD)
    {
        prev = (prev + (S[i] - '0') * (powered_base)) % CONG_MOD;
        ct += modulo[prev];

        modulo[prev]++;
    }

    cout << ct << '\n';
    return 0;
}
