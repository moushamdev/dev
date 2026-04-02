// Problem Link: https://leetcode.com/problems/super-pow/description/

#include <bits/stdc++.h>
using namespace std;

#define solution_exponentiation

#ifdef solution_customDivision

class Solution {
private:
    static constexpr int MOD = 1337;

    bool isZero(const vector<int>& b) {
        for (int d : b)
            if (d != 0) return false;
        return true;
    }

    void div2(vector<int>& b) {
        int carry = 0;
        for (int& d : b) {
            int cur = carry * 10 + d;
            d = cur / 2;
            carry = cur % 2;
        }
        while (b.size() > 1 && b[0] == 0)
            b.erase(b.begin());
    }

public:
    int superPow(int a, vector<int>& b) {
        int res = 1;
        a %= MOD;
        while (!isZero(b)) {
            if (b.back() & 1)
                res = res * a % MOD;
            a = a * a % MOD;
            div2(b);
        }
        return res;
    }
};

#endif

#ifdef solution_exponentiation

class Solution
{
private:
    static constexpr int MOD = 1337;

    int modexp(int a, int e)
    {
        int r = 1;
        a %= MOD;
        while (e)
        {
            if (e & 1)
                r = r * a % MOD;
            a = a * a % MOD;
            e >>= 1;
        }
        return r;
    }

public:
    int superPow(int a, vector<int> &b)
    {
        int res = 1;
        for (int d : b)
            res = modexp(res, 10) * modexp(a, d) % MOD;
        return res;
    }
};

#endif
