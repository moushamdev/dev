// Problem Link: https://www.spoj.com/problems/INVCNT/

#include <bits/stdc++.h>
using namespace std;

#define solution_notDistinct

#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;

template <class T>
using Tree = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
    {
                long long inv_num = 0;

        int n;
        cin >> n;

#if defined(solution_distinct)

        Tree<int> tr;
        
        for (int i = 0; i < n; i++)
        {
            int x;
            cin >> x;
            /*
            Calculate # of elts. in the tree that are greater than x
            (.order_of_key(x) gives the # of elements less than x)
            */
           inv_num += i - tr.order_of_key(x);
           tr.insert(x);
        }

#elif defined(solution_notDistinct)

        Tree<pair<int,int>> tr;

        for (int i = 0; i < n; i++)
        {
            int x;
            cin >> x;

            inv_num += i - tr.order_of_key({x, i});
            tr.insert({x, i});
        }

#else
    #error "Define exactly one of solution_distinct or solution_notDistinct"
#endif

        cout << inv_num << '\n';

    }

    return 0;
}
