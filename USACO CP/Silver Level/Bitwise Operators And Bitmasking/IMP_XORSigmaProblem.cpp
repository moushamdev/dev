// Problem Link: https://atcoder.jp/contests/abc365/tasks/abc365_e

#include <bits/stdc++.h>
using namespace std;

constexpr int DEFENSIVE_CONST = 5;
constexpr int N_MAX = 2e5;
int arr[N_MAX + DEFENSIVE_CONST];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    for (int i = 0; i < N; i++)
        cin >> arr[i];

    // IMP: THE QUESTION ASKS FOR SUBARRAY FO LENGTH >=2 I.E. NOT 1 BUT WE COUNT ALL POSSIBLE SUBSETS INCLUDING LENGTH 1 SO WE REMOVE THEIR RUMS LIKE THIS
    long long ans = -accumulate(v.begin(), v.end(), 0LL); // NOTE: that we use 0LL and not 0 as the ans might be long long we need to consistently thus use long long

    // Note: Understand the problem first, it says to get the xor sum of all the subsets of the array (leaving ofc empty and singleton subsets) so basic target si to form the subsets effciently and more effciently as we need xor which is a bitwise operations
    // Note: XOR of two numbers can be done independently with each respective bits of the numbers and thus for each bit we add all possible xors (by all possible we mean for certain bits for xor = 0 that doesn't contribute)
    for (int i = 0; i < 29; i++) // Each ai is <= 1e8 so we need 30 bits
    {
        int curr = 0; // prefix xor till the current number
        // pref[0] = no. of prefix XORs equal to 0 seen so far
        // pref[1] = no. of prefix XORs equal to 1 seen so far
        vector<int> pref{1, 0}; // xor of 0 elements is 0
        for (int j = 0; j < N; j++)
        {
            curr ^= (arr[j] >> i) & 1; // Shifts ith bit of the number to 0th and then we have & with 1 thus giving 1 if the ith bit of number is 1 and then we xor it to xor till now
            // xor(l, l+1, ...., r) = prefix_xor[r] xor prefix_xor[l-1]
            // we want xor(l, l+1, ...., r) = 1 i.e. how many such subarray possible that end at this current index (r) and have xor = 1 and thus can be added to the ans after ofc multiplying by required power of 2
            // curr xor prefix_xor[l-1] = 1
            // prefix_xor[l-1] = curr ^ 1 as curr = 0 => curr^1 = 1 and vice versa thus making xor always 1
            ans += pref[curr ^ 1] * 1LL << i; // curr ^ 1 gives the required prefix_xor[l-1] and since pref[i] gives no. of prefix_xor ending at r with i therefore we simply need pref[curr ^ 1]
            pref[curr]++;
        }
    }

    cout << ans << '\n';
    return 0;
}
