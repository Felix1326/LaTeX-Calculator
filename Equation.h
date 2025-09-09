#ifndef EQUATION_CLASS
#define EQUATION_CLASS
#include <string>
class Equation
{
    // The equation class is a compostion storing the substring on the current level, and the variable names
    std::string m_equation{};
    std::string* m_variables{}; // a pointer to the beginning of an array of pointers
    int m_var_amt{};
public:
    Equation(std::string_view equation, std::string* variables, int var_amt)
    : m_equation{equation}, m_variables{variables}, m_var_amt{var_amt}
    {}
};
#endif
