//Problem 2 — Time Format Converter

#include <cmath>
#include <cstdio>
#include <iostream>

constexpr short digits = 2;
constexpr short base = 10;

constexpr int min_equiv = 60;
constexpr int hour_equiv = 60 * min_equiv;
constexpr int day_equiv = 24 * hour_equiv;

int main()
{
    unsigned long long secs_input = 1000; //Dummy input
    
    //Get equivalent representation
    int days = ((int)(secs_input / day_equiv)) % (int)pow(base, digits);
    int secs = secs_input % day_equiv;
    int hours = secs / hour_equiv;
    secs %= hour_equiv;
    int mins = secs / min_equiv;
    secs %= min_equiv;
    
    //Print
    printf("%02i:%02i:%02i:%02i\n", days, hours, mins, secs);
    
    return 0;
}

/*
1. Use c libraries as c prefix in headers
2. using zero padding in formatted print statement
*/
