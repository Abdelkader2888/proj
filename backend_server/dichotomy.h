#ifndef DICHOTOMY_H
#define DICHOTOMY_H

#include <QString>
#include <functional>

/// Метод деления пополам для f(x)=0 на [a,b].
class Dichotomy
{
public:
    struct Result {
        double root = 0.0;
        int iterations = 0;
        bool converged = false;
        QString error;
    };

    static Result solve(double a, double b, double epsilon,
                        const std::function<double(double)> &f);
};

#endif // DICHOTOMY_H
