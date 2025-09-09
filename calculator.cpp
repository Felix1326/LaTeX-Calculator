#include "Value.h"
#include <iostream>
#include <cmath>
// operator overloading on a value object will be useful here
double absToRel(double val, double abserror)
{
    return std::abs(abserror/val);
}
double relToAbs(double val, double rel)
{
    return std::abs(rel*val);
}
// We need to define mathematical operations for this new value type
Value operator+(Value a, Value b) 
{
    double newval {a.val + b.val};
    double newabs {a.abserror+b.abserror};
    double newrel {absToRel(newval,newabs)};
    return Value {newval,newabs,newrel};
}
Value operator-(Value a, Value b)
{
    b.val = -b.val;
    return a+b;
}
static void printValue(Value val) // This function is for debugging purposes
{
    std::cout << "Value: " << val.val<< ", Absolute error: " << val.abserror << ", Relative error: "<< val.relerror << '\n';
}

int main()
{
    Value a{1,0.1,0.1};
    Value b{10,0.1,0.01};
    printValue(a-b);
    return 0;
}
