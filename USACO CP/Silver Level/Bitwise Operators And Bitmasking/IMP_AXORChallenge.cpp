// Problem Link: https://www.hackerearth.com/practice/basic-programming/bit-manipulation/basics-of-bit-manipulation/practice-problems/algorithm/xor-challenge-2420f189/

#include <bits/stdc++.h>
using namespace std;

#define solution_Greedy

#ifdef solution_Greedy // O(log C) -> Strictly better code than brute force (enumerating all subsets instead of greedy)

int main()
{
    int C;
    cin >> C;

    int A = 0, B = 0;

    int k = 64 - __builtin_clzll(C);

    for (int i = k - 1; i >= 0; --i)
    {
        long long bit = 1LL << i;

        if ((C & bit) == 0)
        {
            // Both must have 1
            A |= bit;
            B |= bit;
        }
        else
        {
            // Assign to the smaller number
            if (A < B)
                A |= bit;
            else
                B |= bit;
        }
    }

    cout << 1LL * A * B << "\n";
}

#endif

#ifdef solution_BruteForce // O(k . 2^k)

int main()
{
    int c;
    cin >> c;

    int bit_ct = (int)log2(c) + 1;
    int a = 0, b = 0;
    vector<int> set_bits;
    for (int i = 0; i < bit_ct; ++i)
    {
        if (c & (1 << i))
            set_bits.push_back(i);
        else
        {
            a |= 1 << i;
            b |= 1 << i;
        }
    }

    long long ans = -1;
    // set_bits.size() is number of set bits in c so each such bit has 2 choices either gos to a or b
    // i.e. total no. of combinations is 2^(no. of set bits)
    int sz = (1 << set_bits.size());
    // We use mask to represent these decisions, like lets say we have 3 set bits then 000 means give all to b, 001 means bit 0 to a and others to b and so on
    for (int mask = 0; mask < sz; ++mask)
    {
        int a_copy = a, b_copy = b;
        for (int j = 0; j < set_bits.size(); ++j)
        {
            if (mask & (1 << j))
                a_copy |= (1 << set_bits[j]);
            else
                b_copy |= (1 << set_bits[j]);
        }
        ans = max(ans, a_copy * 1LL * b_copy);
    }
    cout << ans << '\n';
}

#endif
