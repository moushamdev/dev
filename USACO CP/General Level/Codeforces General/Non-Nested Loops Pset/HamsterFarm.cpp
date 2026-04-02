#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    long long N; // No. of hamsters
    int K; // No. of types of boxes
    long long min_box;
    cin >> N >> K >> min_box;
    
    long long temp;
    int type = 1;
    for (int i = 1; i < K; i++)
    {
        cin >> temp;
        if (temp < min_box)
        {
            min_box = temp;
            type = i + 1;
        }
    }
    
    long long num = N / min_box;
    
    cout << type << ' ' << num << '\n';
    
    return 0;
}

/*
1. cin isn't a value but a stream so can't be compared
2. Always initialize variables to default value
3. Try not to use max, min as variable names as they may shadow std::min or std::max
*/
