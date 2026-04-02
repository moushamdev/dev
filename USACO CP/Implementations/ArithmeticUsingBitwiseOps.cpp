#include <bits/stdc++.h>
using namespace std;

// The idea is to have a & b i.e. the carrying bits and then add b to a just without the carry and then
// make b the carrying thing just shifted left by 1, we repeat this process till b > 0
int add(int a, int b)
{
    while (b > 0)
    {
        int carry = a & b;
        a ^= b;
        b = carry << 1;
    }
    return a;
}

// b can be said to be 2^(n1) + 2^(n2) + ..... + 2^(nk) so a * b = a*(2^(n1)) + a*(2^(n2))  .....  a * (2^(nk))
// i.e. summation of a << ni for all i such that ith bit in b is set
int prod(int a, int b)
{
    int product = 0;
    while (b > 0)
    {
        if (b & 1)
            c = add(c, a);
        a <<= 1;
        b >>= 1;
    }
    return product;
}
