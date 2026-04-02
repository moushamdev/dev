#include <bits/stdc++.h>
using namespace std;

#define solution_withUpdates

#ifdef solution_withoutUpdates

struct Query
{
    int l, r; // query range [l, r]
    int idx;  // original index of query

    int block_id; // block of l (used for sorting)

    bool operator<(const Query &other) const
    {
        if (block_id != other.block_id)
            return block_id < other.block_id;

        return r < other.r;
    }
};

class MosAlgorithm // Offline range queries on a static array
{
private:
    int n;          // size of the array
    int block_size; // sqrt(n)

    vector<int> arr;  // original array
    vector<int> freq; // freq[x] = how many times x appears in current range

    int distinct_count; // current ans

public:
    MosAlgorithm(const vector<int> &input, int max_value) : n(input.size()), block_size(sqrt(n)), arr(input), freq(max_value + 1), distinct_count(0) {}

    void add(int pos)
    {
        int value = arr[pos];

        freq[value]++;
        if (freq[value] == 1)
            distinct_count++;
    }

    void remove(int pos)
    {
        int value = arr[pos];

        freq[value]--;
        if (freq[value] == 0)
            distinct_count--;
    }

    vector<int> solve(vector<Query> &queries)
    {
        // assign block_id to each query
        for (auto &q : queries)
            q.block_id = q.l / block_size;

        sort(queries.begin(), queries.end());

        vector<int> answers(queries.size());

        // current active range = [curL, curR]
        int curL = 0;
        int curR = -1;

        for (auto &q : queries)
        {
            int L = q.l;
            int R = q.r;

            while (curR < R)
                add(++curR);

            while (curR > R)
                remove(curR--);

            while (curL > L)
                add(--curL);

            while (curL < L)
                remove(curL++);

            answers[q.idx] = distinct_count;
        }

        return answers;
    }
};

#endif

#ifdef solution_withUpdates

struct Query
{
    // [l, r]
    int l;
    int r;
    int time; // no. of updates before this query
    int idx;  // original index of this query
};

struct Update
{
    int index;    // position being updated
    int prev_val; // value before update
    int new_val;  // value after update
};

class MoWithUpdates
{
private:
    int n;          // size of the array
    int block_size; // bock_size ~ N^(2/3)

    vector<int> arr;
    vector<int> freq;

    vector<Query> queries;
    vector<Update> updates;

    int distinct_count;      // current ans
    int curL, curR, curTime; // current stat

    void add(int pos)
    {
        int val = arr[pos];

        freq[val]++;

        if (freq[val] == 1)
            distinct_count++;
    }

    void remove_element(int pos)
    {
        int value = arr[pos];

        freq[value]--;

        if (freq[value] == 0)
            distinct_count--;
    }

    void apply_update(int time_id)
    {

        Update &u = updates[time_id];
        int idx = u.index;

        if (curL <= idx && idx <= curR)
        {
            remove_element(idx);
            arr[idx] = u.new_val;
            add(idx);
        }
        else
            arr[idx] = u.new_val;
    }

    void rollback_update(int time_id)
    {
        Update &u = updates[time_id];
        int idx = u.index;

        if (curL <= idx && idx <= curR)
        {
            remove_element(idx);
            arr[idx] = u.prev_val;
            add(idx);
        }
        else
            arr[idx] = u.prev_val;
    }

public:
    MoWithUpdates(const vector<int> &input, int max_value) : n(input.size()), block_size(max(1, (int)pow(n, 2.0 / 3.0))), arr(input), freq(max_value + 1, 0), distinct_count(0), curL(0), curR(-1), curTime(0) {}

    void add_query(int l, int r)
    {
        queries.push_back({l, r, (int)updates.size(), (int)queries.size()}); // IMP: empace_back WON'T WORK WITHOUT CONSTRUCTOR
    }

    void add_update(int idx, int val)
    {
        updates.push_back({idx, arr[idx], val});
        arr[idx] = val; // temporarily modify to capture correct prev
    }

    vector<int> solve()
    {
        // Restore array for original state
        for (auto &u : updates)
            arr[u.index] = u.prev_val;

        sort(queries.begin(), queries.end(), [&](const Query &a, const Query &b)
             {
        int blockA = a.l / block_size;
        int blockB = b.l / block_size;

        if (blockA != blockB)
            return blockA < blockB;

        int blockRA = a.r / block_size;
        int blockRB = b.r / block_size;

        if (blockRA != blockRB)
            return blockRA < blockRB;

        return a.time < b.time; });

        vector<int> answers(queries.size());

        for (auto &q : queries)
        {
            while (curTime < q.time)
                apply_update(curTime++);

            while (curTime > q.time)
                rollback_update(--curTime);

            while (curR < q.r)
                add(++curR);

            while (curR > q.r)
                remove_element(curR--);

            while (curL < q.l)
                remove_element(curL++);

            while (curL > q.l)
                add(--curL);

            answers[q.idx] = distinct_count;
        }

        return answers;
    }
};

#endif
