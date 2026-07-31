// Problem Link: https://codeforces.com/contest/863/problem/B

#include <bits/stdc++.h>
using namespace std;

#define SOLUTION_PrefixSuffixArray

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    n <<= 1;

    vector<int> weights(n);
    for (int &weight : weights)
        cin >> weight;

    sort(weights.begin(), weights.end());

    // int len_diff = n - 1;
    // vector<int> diff(len_diff); // differnces[i] = weights[i + 1] - weights[i];
    // for (int i = 0; i < len_diff; i+= 2)
    //     diff[i] = weights[i + 1] - weights[i];

    int res = INT_MAX;

#ifdef SOLUTION_BruteForce

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
        {
            int sum = 0;
            for (int k = 0, end_it = n - 1; k < end_it;)
                if ((k != i) && (k != j))
                    if ((k + 1 == i) || (k + 1 == j))
                        if ((k + 2 != i) && (k + 2 != j))
                        {
                            sum += weights[k + 2] - weights[k];
                            k += 3;
                        }
                        else
                        {
                            sum += weights[k + 3] - weights[k];
                            k += 4;
                        }
                    else
                    {
                        sum += weights[k + 1] - weights[k];
                        k += 2;
                    }
                else
                    k += 1;
            res = min(res, sum);
        }
#endif

#ifdef SOLUTION_BruteForce_Cleaner

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
        {
            int sum = 0;

            // Works like search for one person then next throughout
            int first_person = -1;
            for (int k = 0; k < n; k++)
                if ((k != i) && (k != j))
                    // This is the first person
                    if (first_person == -1)
                        first_person = weights[k];
                    // This is the second person
                    else
                    {
                        sum += weights[k] - first_person;
                        first_person = -1;
                    }

            res = min(res, sum);
        }

#endif

#ifdef SOLUTION_PrefixSuffixArray

#endif


    cout << res << '\n';
    return 0;
}
