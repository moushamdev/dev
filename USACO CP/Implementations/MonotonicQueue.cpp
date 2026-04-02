#include <bits/stdc++.h>
using namespace std;

vector<int> nums{1, 2, 3, 5, 4};
deque<int> increasing;
deque<int> decreasing;

for (int e : nums) {
	while (!increasing.empty() && increasing.back() > e) { increasing.pop_back(); }
	increasing.push_back(e);
}

// 1 2 3 4
for (int e : increasing) { cout << e << " "; }

for (int e : nums) {
	while (!decreasing.empty() && decreasing.back() < e) { decreasing.pop_back(); }

	decreasing.push_back(e);
}

// 5 4
for (int e : decreasing) { cout << e << " "; }