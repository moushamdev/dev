#include <bits/stdc++.h>
using namespace std;

class DSU
{
private:
    vector<int> parent, size;
    multiset<int> comps;
    // multimap<int, int> size; won't work as if we store the component size for all components then while merging we need to change for all the elements which is redundant
    // So we care only abt the sizes of the root

public:
    DSU(int n) : parent(n), size(n, 1)
    {
        iota(parent.begin(), parent.end(), 0);
        for (int i = 0; i < n; i++)
            comps.emplace(1);
    }

    // IMP: Path Halving
    inline int find(int x)
    {
        /*
            Every time we halve the path like,
            from 7 -> 6 -> 5 -> 3 -> 1 -> 0
            we get to 7 -> 5 -> 1 -> 0 at the end of first time calling find
        */
        while (parent[x] != x)
        {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    inline void unite(int a, int b)
    {
        a = find(a), b = find(b);
        if (a != b)
        {
            if (size[a] < size[b])
                swap(a, b);

            comps.erase(comps.find(size[a])), comps.erase(comps.find(size[b]));

            parent[b] = a;
            size[a] += size[b];

            comps.emplace(size[a]);
        }
    }

    inline int diff() const noexcept // noexcept means this function will not throw any exceptions
    {
        return *comps.rbegin() - *comps.begin();
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    DSU st(N);

    while (Q--)
    {
        int A, B;
        cin >> A >> B;
        A--, B--;
        st.unite(A, B);
        cout << st.diff() << '\n';
    }

    return 0;
}
