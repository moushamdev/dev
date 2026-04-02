// Problem Link: https://www.hackerearth.com/problem/algorithm/monk-and-divisor-conundrum-56e0eb99/

#include <bits/stdc++.h>
using namespace std;

constexpr int MAX_LIM((int)2e5);
vector<int> arr(MAX_LIM); // IMP: CAN'T USE BITSET AS IT ONLY ILLUSTRATES PRESENCE, BUT INPUT MAY ILLUSTRATE MULTIPLE SAME VALUES AS ELEMENTS OF THE ARRAY
int pre[MAX_LIM];

long long lcm(int a, int b)
{
    int gcd = [](int a, int b) -> int
    {
        while (b != 0)
        {
            int temp = b;
            b = a % b;
            a = temp;
        }

        return a;
    }(a, b);

    return 1LL * a / gcd * b;
}

void precompute()
{
    for (int i = 0; i < MAX_LIM; i++)
    {
        int num = i + 1;
        for (int j = num; j <= MAX_LIM; j += num)
            pre[i] += arr[j - 1];
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    for (int i = 0; i < N; i++)
    {
        int elt;
        cin >> elt;
        arr[elt - 1]++;
    }

    int T;
    cin >> T;

    precompute();

    while (T--)
    {
        int P, Q;
        cin >> P >> Q;
        long long L = lcm(P, Q);
        long long ans = pre[P-1] + pre[Q-1];
        if (L <= MAX_LIM)
            ans -= pre[L-1];
        cout << ans << '\n';
    }

    return 0;
}

/*
1. Use std::bitset::set member function, don't use operator|= as it may not work in gnu, operator= works but still .set() is preferred
*/
