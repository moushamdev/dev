#include <bits/stdc++.h>
using namespace std;

constexpr int submask_count(32);
int cnt[submask_count];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

	while (T--)
	{
		int N;
		cin >> N;

		fill_n(cnt, submask_count, 0);

		for (int i = 0; i < N; i++)
		{
			string s;
			cin >> s;

			// Build vowel mask for the string
			int mask = 0;
			for (char c : s)
				switch (c)
				{
					case 'a' : mask |= (1 << 0); break;
					case 'e' : mask |= (1 << 1); break;
					case 'i' : mask |= (1 << 2); break;
					case 'o' : mask |= (1 << 3); break;
					case 'u' : mask |= (1 << 4); break;
				}

			for (int sub = mask; sub > 0; sub = (sub - 1) & mask) // removes each set bit one by one
				cnt[sub]++;
		}

		long long ans = 0;

		// Iterate through subsets
		for (int mask = 1; mask < submask_count; mask++)
		{
			if (cnt[mask] < 3)
				continue;

			// nC3 = n(n-1)(n-2)/6
			long long ways = 1LL * cnt[mask] * (cnt[mask] - 1) * (cnt[mask] - 2) / 6;

			// Inclusion-exclusion principle
			// odd size -> add, even size -> subtract
			if (__builtin_popcount(mask) & 1)
				ans += ways;
			else
				ans -= ways;
		}
		cout << ans << '\n';
	}

	return 0;
}

/*
1. Switch-case statement working in c++ is not exactly like if-else condition, the program flow directyly goes to matching case then if no break statement then executes all the following cases, so break necessary (it is not just for performance but correctness too)
*/
