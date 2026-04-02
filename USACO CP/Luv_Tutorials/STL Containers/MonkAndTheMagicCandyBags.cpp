// LINK: https://www.hackerearth.com/practice/data-structures/trees/heapspriority-queues/practice-problems/algorithm/monk-and-the-magical-candy-bags/?purpose=login&source=problem-page&update=google

// AFTERWARDS DO WITH PRORITY_QUEUE WHICH IS STRICTLY BETTER THAN MULTISET

#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int num_cases; // 1 <= T <= 10
	cin >> num_cases;

	while (num_cases--)
	{
		int num_bags, mins; // 1 <= N <= 10^5, 0 <= K <= 10^5
		cin >> num_bags >> mins;

		multiset<long long, greater<long long>> bags;
		for (int bag_index = 0; bag_index < num_bags; bag_index++)
		{
			long long value;
			cin >> value;
			bags.insert(value);
		}

		long long consumed = 0;

		while (mins--)
		{
			auto it = bags.begin();
			if (*it == 0) break; // IMPORTANT BREAKING CONDITION
			consumed += *it;
			bags.insert((*it) >> 1);
			bags.erase(it);
		}

		cout << consumed << '\n';
	}

	return 0;
}
