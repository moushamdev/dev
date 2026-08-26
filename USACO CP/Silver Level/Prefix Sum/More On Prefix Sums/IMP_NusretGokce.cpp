// Problem link: https://codeforces.com/gym/104114/problem/N

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, M;
    cin >> n >> M;

    vector<int> grains(n);
    for (int &slice : grains)
        cin >> slice;

    /*
    CORE OBSERVATION: THINK IN STATES AND MATHEMATICALLY DRAW INEQUALITIES
        a[i] = original value at position i
        b[i] = final value at position i
        M = max. allowed difference between adjacent final value

        |b[i] - b[i-1]| <= M

        Original value forces b[j] >= a[j] since we can never decrease a[j]
        this implies, b[j - 1] >= a[j] - M
                      b[j - 2] >= a[j] - 2M

                i.e.  b[i] >= a[j] - M|i - j|
                    for all position i, we need to satisfy this condition for b[i] for all j
                    i.e. the strongest we need to take is b[i] = max over all j (a[j] - M|i-j|)
                                                          (Inequality translatd to equality as total grains to be made as small as possible)

        For all j <= i,
            a[j] - M(i-j) = (a[j] + Mj) - Mi
        Since, Mi is constant
        So we need to maintain max(a[j] + Mj) as we go throught the array

        For all j > i,
            a[j] - M(j-i) = (a[j] - Mj) + Mi
        Again since, Mi is constant
        So we need to maintain max(a[j] - Mj)

        So we do two passes once from left and next from right on the array and do
            b[i] = max(left requirement, right requirement)


    IMP QUESTION: How is it ensured that |b[i+1] - b[i]| <= M even when they are possibly taken from different constraints (the j causing max might be different)

    MATHEMATICAL ARGUMENT: Suppose the maximum at position i comes from constraint A (determined by some position j)
               and that at position i+1 comes from some different constraint B (determine by some position j')
               Since b[i] is max of all constraints
                 => b[i] >= B[i]
               and, B[i+1] <= B[i] + M
               Therefore,
                    b[i+1] = B[i+1] <= B[i] + M <= b[i] + M
               i.e. b[i+1] - b[i] <= M
               Doing same argument in opposite dirction gives, b[i] - b[i+1] <= M
               i.e. |b[i+1] - b[i]| <= M

    INTUITION: Even if B wan't winning the constraint at position i, B was still present there.
               It can't suddenly jump by more than M when moving to i+1.
               So switching from constraint A to constraint B can't create a jump larger than M
    */

    vector<long long> final(n);

    long long max_constraint_l = LLONG_MIN; // IMP: Not 0 as a[j] - Mj can be negative
    for (int i = 0; i < n; i++)
    {
        max_constraint_l = max(max_constraint_l, grains[i] + 1LL * M * i);
        final[i] = max_constraint_l - 1LL * M * i; // IMP: final[i] should be after updating for the i, the max_constraint as the current i, gives b[i] >= a[i] (as M|i-i| = 0) which is essential constraint too
    }

    long long max_constraint_r = LLONG_MIN;
    for (int i = n - 1; i >= 0; i--)
    {
        max_constraint_r = max(max_constraint_r, grains[i] - 1LL * M * i);
        final[i] = max(final[i], max_constraint_r + 1LL * M * i); // IMP: M * i is being calculated as int fisrt so it may overflow so 1LL * M * i is necessary
    }

    for (const long long &elt : final)
        cout << elt << ' ';
    cout << '\n';

    return 0;
}
