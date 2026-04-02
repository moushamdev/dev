#include <bits/stdc++.h>
using namespace std;

unsigned gcd(unsigned a, unsigned b)
{
    while (b != 0)
    {
        int temp = b;
        b = a % b;
        a = temp;
    }

    return a;
}

long long lcm(int a, int b)
{
    return a / gcd(a, b) * b;
}
