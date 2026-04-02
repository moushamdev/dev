// Problem Link: https://cses.fi/file/4fb09a1baa3b27d349808372d926ddb5f14cab6a8f557d9f4ce8b383b6465eb8

#include <bits/stdc++.h>
using namespace std;

constexpr int N_MAX((int)1e5);
pair<int, int> connectors[N_MAX]; // x for bottom, x for top

#define solution_descending

#ifdef solution_ascending

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    for (int i = 0; i < N; i++)
        cin >> connectors[i].first >> connectors[i].second;

    sort(connectors, connectors + N);
    set<int> dp{connectors[0].second};

    for (int i = 1; i < N; i++)
    {
        auto it = dp.upper_bound(connectors[i].second);
        if (it != dp.begin())
            dp.erase(--it);
        dp.emplace(connectors[i].second);
    }

    cout << dp.size() << '\n';
    return 0;
}

#endif

#ifdef solution_descending

#include <bits/stdc++.h>
using namespace std;

int lis = 0;
pair<int, int> a[100000];
set<int> s;

int main() {
	iostream::sync_with_stdio(false);
	cin.tie(0);
	int n;
	cin >> n;
	for (int i = 0; i < n; i++) cin >> a[i].first >> a[i].second;
	sort(a, a + n, greater<pair<int, int>>());
	// finding the LIS of a reversed array = finding the LDS
	for (int i = 0; i < n; i++) {
		if (s.upper_bound(a[i].second) == s.end()) lis++;
		else s.erase(s.upper_bound(a[i].second));
		s.insert(a[i].second);
	}
	cout << lis;
}

#endif

// IMP: WE USE SET OVER VECTOR TO MAKE FASTER SEARCH (upper_bound)
