// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=435

#include <bits/stdc++.h>
using namespace std;

#define solution_Recursive

#ifdef solution_Recursive

long long dp[19][50][2][2]; // dp[pos][k][under][started]
string num;

/** Reset the dp array to its initial values. */
void reset()
{
    for (int i = 0; i < 19; i++)
        for (int j = 0; j < 50; j++)
            for (int k = 0; k < 2; k++)
                for (int l = 0; l < 2; l++)
                    dp[i][j][k][l] = -1;
}

/**
 * Calculate the number of sequences whose digits consist of at least half targ.
 * If targ2 is not -1, then calculate the number of sequences whose digits are
 * exactly half targ and half targ2.
 * @param pos the starting position
 * @param k counter for the number of the target digit targ
 * @param under if the current sequence is smaller than the given upperbound
 * @param started if the sequence has any digit other than leading zeros
 */
long long solve_dp(int pos, int k, bool under, bool started, int targ, int targ2) // targ2 only for duplicate cases
{
    // base case: the sequence has reached the maximal length
    if (pos == num.size())
    {
        // edge case: the sequence only contains zeros, i.e. did not start
        if (!started)
            return 0;

        if (targ2 != -1) // Duplicate removal mode
        {
            if (k == 20)
                return 1;
            else
                return 0;
        }

        if (k >= 20)
            return 1;
        else
            return 0;
    }

    if (dp[pos][k][under][started] != -1)
        return dp[pos][k][under][started];

    long long ans = 0;
    for (int i = 0; i <= 9; i++)
    {
        int digit_diff = num[pos] - '0';
        /*
         * If the sequence will be larger than the upperbound, then we can
         * terminate
         */
        if (!under && i > digit_diff)
            break;

        /*
         * If the new digit is smaller than the one in the upperbound, then any
         * child sequence can't be larger than than upperbound as this digit is
         * more significant than any following one
         */
        bool is_under = under;
        if (i < digit_diff)
            is_under = true;

        // the sequence has started if any digits until pos is other than 0
        bool is_started = started || i != 0;

        /*
         * If we want to count how many sequences have exactly half digits of
         * targ and half of targ2, then any other number than targ or targ2
         * doesn't matter
         */
        if (is_started && targ2 != -1 && i != targ && i != targ2)
            continue;

        /*
         * The count for target digit targ is increased by one if i is targ, or
         * decreased by one otherwise.
         */
        int new_k = k;
        if (is_started)
        {
            if (targ == i)
                new_k = k + 1;
            else
                new_k = k - 1;
        }
        ans += solve_dp(pos + 1, new_k, is_under, is_started, targ, targ2);
    }
    return dp[pos][k][under][started] = ans;
}

/** Count interesting sequences that are less or equal ubound */
long long count_interesting_to(long long ubound)
{
    num = to_string(ubound);
    long long ans = 0;
    for (int i = 0; i <= 9; i++)
    {
        reset();
        ans += solve_dp(0, 20, false, false, i, -1);
    }

    /*
     * If a sequence's digits consist of exactly half i and half j, then it will
     * be counted twice. We have to subtract duplicates to avoid overcount.
     */
    long long duplicates = 0;
    for (int i = 0; i <= 9; i++)
    {
        for (int j = 0; j <= 9; j++)
        {
            reset();
            duplicates += solve_dp(0, 20, false, false, i, j);
        }
    }
    return ans - (duplicates >> 1);
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    freopen("odometer.in", "r", stdin);
    freopen("odometer.out", "w", stdout);

    long long X, Y;
    cin >> X >> Y;

    cout << count_interesting_to(Y) - count_interesting_to(X - 1);
    return 0;
}

#endif

#ifdef solution_Iterative

constexpr int DIGITS(19);
constexpr int MAX_DIGITS(20);    // 19 digits + 1.... as 0 means no digit placed yet, 1 means 1 diigt placed till 19 means 19 digits placed so lenght = 20
constexpr int BALANCE_RANGE(39); // IMP: -19 TO 19 IS NOT 38 LENGTH AS -1 TO -19 IS 19 PLUS 0 IS 20 PLUS 1 TO 19 IS 19 SO 39
constexpr int BOOL_STATES(2);    // true or false
constexpr int BASE(10);

// In general if substr etc not required then const string& is more optimal than const string_view, however if usbstr etc required without making copy then string_view better (as you can't pass string_view if parameter is const string&, but can pass string in const string_view)
// NOTE: It is advisable never to use const string_view& as string_view itself is just a view, so using refernce makes it less optimal due to refernence semantics, instead normal const string_view can eb optimized by compiler better
long long count(const string &s) // returns no. of interesting numbers <= u
{
    int n = s.size(); // In general though using log10 is more optimal to get the no. of digits of the number (base 10)
    long long total = 0;

    auto id = [&](int d, int b, int t, int s) -> int
    { return (((d * BALANCE_RANGE + b) * BOOL_STATES + t) * BOOL_STATES + s); }; // IMP: MORE THAN 2 STATES DP FLATTENED

    for (int target = 0; target < BASE; target++)
    {
        // pos, balance, tight, started
        /*
        IMP CONCEPT:
          - tight = true means that the number we formed has same prefix as input, like prefix of input example 5387 is empty for length 0, 5 for length 1, 53 for lenght 2, and so on...
          - before writing anything, we have empty for length 0 and so does prefix of input so tight = true
          - and so on, tight checks the prefix of input and compares with out number
          - if tight = false, then number already smaller than inut so  then next digits can be anythgin otherwise bounded by input
        */
        static long long dp[MAX_DIGITS * BALANCE_RANGE * BOOL_STATES * BOOL_STATES]; // dp[i][j][k][l] is the no. of ways to choose the first i digits such that the balance is j - DIGITS, k says if we are tight or not and l tells whether the number has started (non-leading-zero digit placed)
        memset(dp, 0, sizeof(dp));                                                   // IMP: STATIC MEANS CREATED ONLY ONCE AND USED IN ALL ITERATIONS SO WE NEED TO RESET
        dp[id(0, 19, 1, 0)] = 1;                                                     // BASE CASE: placed 0 digits, balance = 19 - DIGITS = 0, still <= input, number not started

        for (int pos = 0; pos < n; pos++)
        {
            for (int bal = 0; bal < BALANCE_RANGE; bal++)
            {
                for (int tight = 0; tight < BOOL_STATES; tight++)
                {
                    for (int started = 0; started < BOOL_STATES; started++)
                    {
                        long long curr = dp[id(pos, bal, tight, started)];
                        if (curr)
                        {
                            int limit = tight ? s[pos] - '0' : BASE - 1; // s[pos] is a character so we do s[pos] - '0' to get true no. like '0' = 48, '1' = 49 so '1' - '0' is 1
                            for (int d = 0; d <= limit; d++)             // try all the possible digits
                            {
                                int nstarted = started || (d != 0); // started only if it was previosuly started or d is non zero
                                // Although nstarted = started || d works still started is bool whereas d is int is semantically not correct so better to use d != 0
                                int nbal = bal; // copying initial balance to be changed if required afterwards

                                if (nstarted) // nbal can be affected only if the number has yet started
                                {
                                    if (d == target)
                                        nbal++; // balance increases as the digit is target
                                    else
                                        nbal--; // since the digit ain't target so naturally balance decreases
                                }

                                int ntight = tight && d == limit;
                                dp[id(pos + 1, nbal, ntight, nstarted)] += curr;
                            }
                        }
                    }
                }
            }
        }

        for (int bal = DIGITS; bal < BALANCE_RANGE; bal++) // balance >= 0
            for (int tight = 0; tight < BOOL_STATES; tight++)
                total += dp[id(n, bal, tight, 1)];
    }

    // Duplicate fix (e.g. some numbers can be 1122 where it is counted for both 1 and 2 so those kind of nos. need to be calculated)
    long long dup = 0;
    for (int a = 0; a < BASE; a++)
    {
        for (int b = a + 1; b < BASE; b++)
        {
            // We have choosed unordered digit pairs {a, b}

            static long long dp[MAX_DIGITS * BALANCE_RANGE * BOOL_STATES * BOOL_STATES];
            memset(dp, 0, sizeof(dp));
            dp[id(0, 19, 1, 0)] = 1; // Redo the base case as in previous loop

            for (int pos = 0; pos < n; pos++)
            {
                for (int bal = 0; bal < BALANCE_RANGE; bal++)
                {
                    for (int tight = 0; tight < BOOL_STATES; tight++)
                    {
                        for (int started = 0; started < BOOL_STATES; started++)
                        {
                            long long curr = dp[id(pos, bal, tight, started)];
                            if (curr)
                            {
                                int limit = tight ? s[pos] - '0' : BASE - 1;

                                for (int d = 0; d <= limit; d++)
                                {
                                    if (started && d != a && d != b) // selected digit must be one of a and b
                                        continue;

                                    int nstarted = started || (d != 0);
                                    int nbal = bal;

                                    if (nstarted)
                                    {
                                        if (d == a)
                                            nbal++;
                                        else
                                            nbal--;
                                    }

                                    int ntight = tight && d == limit;
                                    dp[id(pos + 1, nbal, ntight, nstarted)] += curr;
                                }
                            }
                        }
                    }
                }
            }

            for (int tight = 0; tight < BOOL_STATES; tight++)
                dup += dp[id(n, DIGITS, tight, 1)];
        }
    }

    return total - dup;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long x, y; // string gives digit by digit access
    cin >> x >> y;

    string sx = to_string(x - 1), sy = to_string(y); // While using to_string(x-1) make sure that x >= 1

    cout << count(sy) - count(sx);
    return 0;
}

#endif
