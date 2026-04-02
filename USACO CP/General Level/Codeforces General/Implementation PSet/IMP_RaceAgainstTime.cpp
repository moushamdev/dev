#include <iostream>
using namespace std;

bool is_between_clockwise(int start, int end, int point)
{
    // Check if point is strictly between start and end going clockwise
    if (start < end)
    {
        return start < point && point < end;
    }
    else
    { // wraps around 0
        return point > start || point < end;
    }
}

int main()
{
    int h, m, s, t1, t2;
    cin >> h >> m >> s >> t1 >> t2;

    // Scale everything by 120 to avoid floating point
    // 1 degree = 120 units
    // Full circle = 360 * 120 = 43200 units

    // Hour hand: 30 deg/hour = 3600 units/hour
    //            0.5 deg/min = 60 units/min
    //            1/120 deg/sec = 1 unit/sec
    int hour_pos = (h % 12) * 3600 + m * 60 + s;

    // Minute hand: 6 deg/min = 720 units/min
    //              0.1 deg/sec = 12 units/sec
    int minute_pos = m * 720 + s * 12;

    // Second hand: 6 deg/sec = 720 units/sec
    int second_pos = s * 720;

    // Convert t1 and t2 to units
    // Each hour mark is at 30 degrees = 3600 units
    int t1_pos = (t1 % 12) * 3600;
    int t2_pos = (t2 % 12) * 3600;

    if ((is_between_clockwise(t1_pos, t2_pos, hour_pos) && is_between_clockwise(t1_pos, t2_pos, minute_pos) && is_between_clockwise(t1_pos, t2_pos, second_pos)) || (!is_between_clockwise(t1_pos, t2_pos, hour_pos) && !is_between_clockwise(t1_pos, t2_pos, minute_pos) && !is_between_clockwise(t1_pos, t2_pos, second_pos)))
    {
        cout << "YES" << endl;
    }
    else
    {
        cout << "NO" << endl;
    }

    return 0;
}

/*
1. Handle circular arrangement
2. Handling hour to 60 conversion (NOTE: General convention is to hold 0 instead of 60 as it is more clear and effectively reduces the hour min relation complexity)
3. Handling clock time management (Unit determination and conversion) -> Use degree positioning
4. use \n when flush not needed
5. Lazy evaluation and correct use of short circuit in booleans
*/
