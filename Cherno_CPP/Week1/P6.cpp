//Problem 6 — Ray Reflection Until Corner

#include <cmath>
#include <iostream>

//Structures
struct angle{
    int dy;
    int dx;
};

//Prototypes
angle lowest(angle theta);
int gcd_calc(int a, int b);

int main()
{
    //Dummy inputs
    int H = 25, W = 50;
    angle theta = {5, 4};
    
    long long reflections, x, y, gcd;
    
    //Assume negative slopes to be considered absolute values
    theta.dy = abs(theta.dy);
    theta.dx = abs(theta.dx);
    if (!theta.dx || !theta.dy)
    {
        reflections = 0;
        goto output;
    }
    
    //Get dy and dx in lowest terms
    theta = lowest(theta);
    
    /*
    Get number of reflections by solving equations:
    hH / wW = dy / dx
    i.e. hH(dx) = wW(dy)
    i.e. the first positive solution for h, w exists exists for h = W(dy) / g and w = H(dx) / g
         where g is gcd(W(dy), H(dx))
    */
    y = W * theta.dy;
    x = H * theta.dx;
    gcd = gcd_calc(y, x);
    reflections = (y / gcd) + (x / gcd) - 2;
    
    //Output reflection number
    output:
    std::cout << reflections << std::endl;
    return 0;
}

angle lowest(angle theta)
{
    //Calculate gcd
    int gcd = gcd_calc(theta.dy, theta.dx);
    
    //Return lowest theta
    theta.dy /= gcd;
    theta.dx /= gcd;
    return theta;
}

int gcd_calc(int a, int b)
{
    while(a && b)
    {
        if (a > b)
            a %= b;
        else
            b %= a;
    }
    return a ? a : b;
}

/*
1. Think reflections as grid in cartesian plane (visualize)
2. Solving linear diophantine
3. Pulvarizer / gcd calculation using division algorithm
*/
