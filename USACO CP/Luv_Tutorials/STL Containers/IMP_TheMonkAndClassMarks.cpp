// LINK: https://www.hackerearth.com/problem/algorithm/the-monk-and-class-marks/

#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int num;
	cin >> num;

	map<int, multiset<string>, greater<int>> students; // IMP: DON'T CONSIDER NAMES TO BE UNIQUE, ALTHOUGH THAT IS THE COMMON CASE IN REAL LIFE BUT PROGRAMS SHOULD BE SAFE ANYWAYS BE IT COMMON OR NOT
	while (num--)
	{
		int marks;
		string name;
		cin >> name >> marks;
		students[marks].insert(name);
	}

	for (const auto& elt : students)
		for (const auto& student : elt.second)
			cout << student << ' ' << elt.first << '\n';

	return 0;
}

/*
1. Make sure to print newline as required in output formatting
*/
